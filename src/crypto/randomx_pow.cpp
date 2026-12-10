// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#include <crypto/randomx_pow.h>

#include <randomx.h>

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
