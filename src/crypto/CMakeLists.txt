# Copyright (c) 2023-present The Bitcoin Core developers
# Distributed under the MIT software license, see the accompanying
# file COPYING or https://opensource.org/license/mit/.

add_library(bitcoin_crypto STATIC EXCLUDE_FROM_ALL
  aes.cpp
  chacha20.cpp
  chacha20poly1305.cpp
  hex_base.cpp
  hkdf_sha256_32.cpp
  hmac_sha256.cpp
  hmac_sha512.cpp
  muhash.cpp
  poly1305.cpp
  ripemd160.cpp
  sha1.cpp
  sha256.cpp
  sha256_sse4.cpp
  sha3.cpp
  sha512.cpp
  siphash.cpp
  ../support/cleanse.cpp
)

target_link_libraries(bitcoin_crypto
  PRIVATE
    core_interface
)

# Orenvium: RandomX proof-of-work (vendored tevador/RandomX v1.2.1, BSD-3).
# Override the RandomX checkout with -DORVM_RANDOMX_DIR=/path/to/RandomX.
# Defaults keep the existing Windows/Linux build trees working from one tracked file.
if(NOT ORVM_RANDOMX_DIR)
  if(WIN32)
    set(ORVM_RANDOMX_DIR "C:/Users/TOP TEK/Orenvium/vendor/RandomX")
  else()
    set(ORVM_RANDOMX_DIR "/build/RandomX")
  endif()
endif()
target_sources(bitcoin_crypto PRIVATE randomx_pow.cpp randomx_miner.cpp)
target_include_directories(bitcoin_crypto PRIVATE "${ORVM_RANDOMX_DIR}/src")
if(WIN32)
  target_link_libraries(bitcoin_crypto PUBLIC "${ORVM_RANDOMX_DIR}/build/randomx.lib" Advapi32)
else()
  target_link_libraries(bitcoin_crypto PUBLIC "${ORVM_RANDOMX_DIR}/build/librandomx.a" pthread)
endif()

if(HAVE_SSE41)
  target_compile_definitions(bitcoin_crypto PRIVATE ENABLE_SSE41)
  target_sources(bitcoin_crypto PRIVATE sha256_sse41.cpp)
  set_property(SOURCE sha256_sse41.cpp PROPERTY
    COMPILE_OPTIONS ${SSE41_CXXFLAGS}
  )
endif()

if(HAVE_AVX2)
  target_compile_definitions(bitcoin_crypto PRIVATE ENABLE_AVX2)
  target_sources(bitcoin_crypto PRIVATE sha256_avx2.cpp)
  set_property(SOURCE sha256_avx2.cpp PROPERTY
    COMPILE_OPTIONS ${AVX2_CXXFLAGS}
  )
endif()

if(HAVE_SSE41 AND HAVE_X86_SHANI)
  target_compile_definitions(bitcoin_crypto PRIVATE ENABLE_SSE41 ENABLE_X86_SHANI)
  target_sources(bitcoin_crypto PRIVATE sha256_x86_shani.cpp)
  set_property(SOURCE sha256_x86_shani.cpp PROPERTY
    COMPILE_OPTIONS ${SSE41_CXXFLAGS} ${X86_SHANI_CXXFLAGS}
  )
endif()

if(HAVE_ARM_SHANI)
  target_compile_definitions(bitcoin_crypto PRIVATE ENABLE_ARM_SHANI)
  target_sources(bitcoin_crypto PRIVATE sha256_arm_shani.cpp)
  set_property(SOURCE sha256_arm_shani.cpp PROPERTY
    COMPILE_OPTIONS ${ARM_SHANI_CXXFLAGS}
  )
endif()
