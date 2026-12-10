// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#include <crypto/randomx_miner.h>

#include <randomx.h>

#include <cstring>
#include <mutex>
#include <thread>
#include <vector>

struct OrvmFullMiner::Impl {
    randomx_flags flags{};
    randomx_cache* cache{nullptr};
    randomx_dataset* dataset{nullptr};
    unsigned char seed[64]{};
    size_t seed_len{0};
    bool have_seed{false};

    ~Impl() {
        if (dataset) randomx_release_dataset(dataset);
        if (cache) randomx_release_cache(cache);
    }
};

OrvmFullMiner::OrvmFullMiner() : m_impl(std::make_unique<Impl>()) {}
OrvmFullMiner::~OrvmFullMiner() = default;

bool OrvmFullMiner::HasSeed() const { return m_impl->have_seed; }

bool OrvmFullMiner::SetSeed(const unsigned char* seed, size_t seed_len, int initThreads)
{
    Impl& s = *m_impl;
    if (seed_len > sizeof(s.seed)) return false;
    if (s.have_seed && seed_len == s.seed_len && std::memcmp(seed, s.seed, seed_len) == 0) {
        return true; // unchanged
    }
    randomx_flags flags = randomx_get_flags() | RANDOMX_FLAG_FULL_MEM;

    randomx_cache* cache = randomx_alloc_cache(flags);
    if (!cache) { // JIT/large-page flags can fail on some hosts; retry with defaults
        flags = randomx_get_flags() | RANDOMX_FLAG_FULL_MEM;
        cache = randomx_alloc_cache(randomx_get_flags());
        if (!cache) return false;
    }
    randomx_init_cache(cache, seed, seed_len);

    randomx_dataset* dataset = randomx_alloc_dataset(flags);
    if (!dataset) { randomx_release_cache(cache); return false; }

    const unsigned long count = randomx_dataset_item_count();
    int nthreads = initThreads > 0 ? initThreads : 1;
    if (nthreads > 64) nthreads = 64;
    std::vector<std::thread> workers;
    const unsigned long per = count / nthreads;
    for (int i = 0; i < nthreads; ++i) {
        const unsigned long start = per * i;
        const unsigned long n = (i == nthreads - 1) ? (count - start) : per;
        workers.emplace_back([=] { randomx_init_dataset(dataset, cache, start, n); });
    }
    for (auto& w : workers) w.join();

    // Swap in the new dataset; the cache is no longer needed for full-mem VMs.
    if (s.dataset) randomx_release_dataset(s.dataset);
    if (s.cache) randomx_release_cache(s.cache);
    s.cache = nullptr;        // not retained: full-mem VMs read from the dataset
    randomx_release_cache(cache);
    s.dataset = dataset;
    s.flags = flags;
    std::memcpy(s.seed, seed, seed_len);
    s.seed_len = seed_len;
    s.have_seed = true;
    return true;
}

namespace {
// Return true if the 32-byte RandomX output, read little-endian, is <= target_be
// (a big-endian 256-bit target). Compares most-significant byte first.
inline bool HashMeetsTarget(const unsigned char hash_le[32], const unsigned char target_be[32])
{
    for (int i = 0; i < 32; ++i) {
        unsigned char h = hash_le[31 - i]; // little-endian hash -> most-significant byte first
        if (h < target_be[i]) return true;
        if (h > target_be[i]) return false;
    }
    return true; // equal
}
} // namespace

bool OrvmFullMiner::Grind(const unsigned char* header, size_t header_len, int nonceOffset,
                          const unsigned char target_be[32], uint32_t startNonce, int threads,
                          std::atomic<bool>* stop, uint32_t& foundNonce, unsigned char outHash[32],
                          std::atomic<uint64_t>* hashesDone)
{
    Impl& s = *m_impl;
    if (!s.have_seed || !s.dataset) return false;
    if (nonceOffset < 0 || size_t(nonceOffset) + 4 > header_len) return false;
    int nthreads = threads > 0 ? threads : 1;
    if (nthreads > 128) nthreads = 128;

    std::atomic<uint64_t> nextBlock{0};     // block index; each block is kStride nonces
    std::atomic<bool> found{false};
    std::mutex resultMtx;
    uint32_t resultNonce = 0;
    unsigned char resultHash[32];
    constexpr uint32_t kStride = 256;
    const uint64_t totalBlocks = (uint64_t{1} << 32) / kStride; // nonce space / stride

    auto worker = [&]() {
        randomx_vm* vm = randomx_create_vm(s.flags, nullptr, s.dataset);
        if (!vm) return;
        std::vector<unsigned char> buf(header, header + header_len);
        unsigned char h[32];
        uint64_t localDone = 0;
        while (!found.load(std::memory_order_relaxed) &&
               (!stop || !stop->load(std::memory_order_relaxed))) {
            const uint64_t blk = nextBlock.fetch_add(1, std::memory_order_relaxed);
            if (blk >= totalBlocks) break; // nonce space exhausted
            const uint32_t base = startNonce + uint32_t(blk * kStride);
            for (uint32_t j = 0; j < kStride; ++j) {
                const uint32_t nonce = base + j;
                std::memcpy(buf.data() + nonceOffset, &nonce, 4); // x86 is little-endian
                randomx_calculate_hash(vm, buf.data(), buf.size(), h);
                ++localDone;
                if (HashMeetsTarget(h, target_be)) {
                    std::lock_guard<std::mutex> lk(resultMtx);
                    if (!found.exchange(true)) {
                        resultNonce = nonce;
                        std::memcpy(resultHash, h, 32);
                    }
                    break;
                }
                if (found.load(std::memory_order_relaxed)) break;
            }
            if (hashesDone && (localDone >= 1024)) {
                hashesDone->fetch_add(localDone, std::memory_order_relaxed);
                localDone = 0;
            }
        }
        if (hashesDone && localDone) hashesDone->fetch_add(localDone, std::memory_order_relaxed);
        randomx_destroy_vm(vm);
    };

    std::vector<std::thread> pool;
    for (int i = 0; i < nthreads; ++i) pool.emplace_back(worker);
    for (auto& t : pool) t.join();

    if (found.load()) {
        foundNonce = resultNonce;
        std::memcpy(outHash, resultHash, 32);
        return true;
    }
    return false;
}
