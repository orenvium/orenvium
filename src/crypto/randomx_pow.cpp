// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#include <crypto/randomx_pow.h>

#include <randomx.h>

#include <cstring>
#include <mutex>

int OrvmRandomXSeedHeight(int height, int epoch, int lag)
{
    if (epoch <= 0) return 0;
    if (height < epoch + lag) return 0;       // first epoch: use the fixed/genesis key
    int boundary = (height / epoch) * epoch;  // start of the current epoch
    if (height - boundary < lag) boundary -= epoch;  // too close: step back one epoch
    return boundary < 0 ? 0 : boundary;
}

namespace {
std::mutex g_rx_mutex;
randomx_cache* g_rx_cache = nullptr;
randomx_vm* g_rx_vm = nullptr;
unsigned char g_rx_seed[32];
size_t g_rx_seed_len = 0;
bool g_rx_have_seed = false;
} // namespace

void OrvmRandomXVerifyHash(const unsigned char* seed, size_t seed_len,
                           const unsigned char* input, size_t input_len,
                           unsigned char out[32])
{
    std::lock_guard<std::mutex> lock(g_rx_mutex);
    bool same = g_rx_have_seed && seed_len == g_rx_seed_len && seed_len <= sizeof(g_rx_seed)
                && std::memcmp(seed, g_rx_seed, seed_len) == 0;
    if (!same) {
        randomx_flags flags = randomx_get_flags();
        if (!g_rx_cache) g_rx_cache = randomx_alloc_cache(flags);
        randomx_init_cache(g_rx_cache, seed, seed_len);
        if (g_rx_vm) { randomx_destroy_vm(g_rx_vm); g_rx_vm = nullptr; }
        g_rx_vm = randomx_create_vm(flags, g_rx_cache, nullptr);
        if (seed_len <= sizeof(g_rx_seed)) { std::memcpy(g_rx_seed, seed, seed_len); g_rx_seed_len = seed_len; }
        g_rx_have_seed = true;
    }
    randomx_calculate_hash(g_rx_vm, input, input_len, out);
}

void OrvmRandomXHashLight(const unsigned char* seed, size_t seed_len,
                          const unsigned char* input, size_t input_len,
                          unsigned char out[32])
{
    // Recommended CPU flags (JIT/AES/Argon2 as available). No FULL_MEM: light
    // mode uses the ~256 MiB cache only, with no 2+ GiB dataset, so it is safe
    // for every validating node.
    randomx_flags flags = randomx_get_flags();
    randomx_cache* cache = randomx_alloc_cache(flags);
    randomx_init_cache(cache, seed, seed_len);
    randomx_vm* vm = randomx_create_vm(flags, cache, nullptr);
    randomx_calculate_hash(vm, input, input_len, out);
    randomx_destroy_vm(vm);
    randomx_release_cache(cache);
}
