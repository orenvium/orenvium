// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#ifndef BITCOIN_CRYPTO_RANDOMX_POW_H
#define BITCOIN_CRYPTO_RANDOMX_POW_H

#include <cstddef>

// Epoch seed-height selection (pure, deterministic). The RandomX key for a block
// at `height` is the hash of the block at the returned height on the block's OWN
// chain, so it is deterministic across reorgs and alternative chains, and the
// seed block is always at least `lag` blocks back (so it is final before use).
int OrvmRandomXSeedHeight(int height, int epoch, int lag);

// Thread-safe RandomX verification hash (light mode). Caches one cache+VM and
// re-keys only when `seed` changes, so sequential verification within one epoch
// is cheap. seed is typically a 32-byte block hash.
void OrvmRandomXVerifyHash(const unsigned char* seed, size_t seed_len,
                           const unsigned char* input, size_t input_len,
                           unsigned char out[32]);

// Orenvium RandomX proof-of-work hash, light (verification) mode.
//
// Initialises a RandomX cache keyed by `seed` (the epoch seed hash) and hashes
// `input` (the 80-byte block header), writing 32 bytes to `out`. The resulting
// hash is independent of JIT/interpreter mode, so validators and miners agree.
//
// EXPERIMENTAL: this is the RandomX building block for the orenvium-randomx
// branch. It is NOT yet wired into CheckProofOfWork. It allocates and frees a
// cache + VM on every call, which is correct but slow; consensus validation
// must go through a VM manager that caches one VM per epoch seed. RandomX PoW
// requires independent security review before any mainnet use.
void OrvmRandomXHashLight(const unsigned char* seed, size_t seed_len,
                          const unsigned char* input, size_t input_len,
                          unsigned char out[32]);

#endif // BITCOIN_CRYPTO_RANDOMX_POW_H
