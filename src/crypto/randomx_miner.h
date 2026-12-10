// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#ifndef BITCOIN_CRYPTO_RANDOMX_MINER_H
#define BITCOIN_CRYPTO_RANDOMX_MINER_H

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <memory>

// Orenvium RandomX full-dataset CPU miner engine (fast "mining mode", ~2.3 GiB
// dataset), used by the desktop wallet's one-click Mining tab. It is deliberately
// self-contained: it depends only on <randomx.h>, never on Bitcoin consensus
// headers, so the target comparison is passed in as big-endian bytes.
class OrvmFullMiner
{
public:
    OrvmFullMiner();
    ~OrvmFullMiner();
    OrvmFullMiner(const OrvmFullMiner&) = delete;
    OrvmFullMiner& operator=(const OrvmFullMiner&) = delete;

    // (Re)build the full dataset for this epoch seed. Expensive (~2.3 GiB,
    // multi-threaded). No-op if the seed is unchanged. Returns false on allocation
    // failure (e.g. not enough RAM / large pages), in which case HasSeed() stays as
    // it was.
    bool SetSeed(const unsigned char* seed, size_t seed_len, int initThreads);
    bool HasSeed() const;

    // Grind the 4-byte little-endian nonce field at header[nonceOffset..+4) from
    // startNonce upward with `threads` workers until RandomX(header), interpreted
    // little-endian, is <= target (supplied big-endian in target_be[32]), or *stop
    // becomes true, or the 32-bit nonce space is exhausted. On a hit: returns true,
    // sets foundNonce and outHash[32]. *hashesDone is incremented as work proceeds
    // (may be null). The dataset must have been built via SetSeed() first.
    bool Grind(const unsigned char* header, size_t header_len, int nonceOffset,
               const unsigned char target_be[32], uint32_t startNonce, int threads,
               std::atomic<bool>* stop, uint32_t& foundNonce, unsigned char outHash[32],
               std::atomic<uint64_t>* hashesDone);

private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};

#endif // BITCOIN_CRYPTO_RANDOMX_MINER_H
