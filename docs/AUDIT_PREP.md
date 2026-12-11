# Orenvium — Independent Security Audit Preparation Package

**This is an internal self-review to scope an independent audit. It is NOT an
independent third-party security audit and must not be presented as one.**
Mainnet stays launch-locked (`CMainParams::m_launch_locked = true`,
`src/kernel/chainparams.cpp:155`; enforced in `src/init.cpp:905`) until a genuine
independent audit is complete.

- Source commit under review: `b91d68847df0ae63dcd5b5c0e8c902598ddb300d`
- Base: Bitcoin Core v29.5.0 (MIT). Orenvium deltas: RandomX PoW, LWMA, chain params.
- Review method: source reading + the `feature_orenvium*` functional suite + an
  isolated two-node mainnet dry-run (ephemeral, unlocked build, never released).

## Frozen parameters (must not change)
23,000,000 ORVM cap · 2,000,000 ORVM founder @ block 1 · 20 ORVM initial reward ·
120 s blocks · 525,000-block halving · RandomX PoW · LWMA · mainnet P2P 9833 ·
genesis `261a0927665c01fcb40f6e8b34ec08f1c74a0e617cb7bb2d7ca8e07b64bc35ec` ·
founder script `0014f14d815447e7e010d4c3a75e483f58b905c1548c`.

## Checklist (status · evidence · residual risk for the auditor)

| Area | Status | Evidence | Residual risk to audit |
|------|--------|----------|------------------------|
| Consensus (founder) | Reviewed-OK | `validation.cpp:2726-2727` reward = fees+subsidy+founder; `feature_orenvium.py`: founder cannot be omitted/redirected/altered, block-1 only | Edge cases around fee+founder interaction at block 1 |
| RandomX validation | Reviewed-OK | sole PoW; `feature_orenvium_randomx.py`: SHA-256d block REJECTED (no fallback); epoch seed `feature_orenvium_randomx_paths.py` | Seed-epoch boundary (2048) + seed-lag (64) correctness at reorgs |
| Difficulty (LWMA) | Reviewed-RISK | `pow.cpp:14,24,58` LWMA-1, window 90, per-block retarget | **Low initial difficulty by design** (powLimit ~2^240): a modest miner can race early blocks; LWMA timestamp sensitivity — see "launch risks" |
| Chainwork | Reviewed-OK | standard Core accumulation; LWMA sets per-block target | Confirm chainwork monotonicity with per-block retarget |
| Timestamp manipulation | Reviewed-RISK | MTP rules inherited; LWMA consumes timestamps | LWMA is sensitive to timestamp spoofing within MTP/FTL bounds; auditor should model it |
| Max supply cap | Reviewed-OK | `consensus/amount.h:26` MAX_MONEY=23,000,000·COIN; MoneyRange enforced | Integer-truncation total ≈ 22,999,999.93 < cap (verify independently) |
| Coinbase maturity | Reviewed-OK | `consensus/consensus.h:19` COINBASE_MATURITY=100 | Confirm founder output also matures (same rule) |
| Double spending | Reviewed-OK | standard UTXO/mempool; `feature_orenvium_p2p.py` transfer | Mempool policy under 120 s blocks |
| Reorg | Reviewed-OK | `feature_orenvium_randomx_paths.py`: invalidate→mine→reconsider; reindex | Deep reorg cost under low early difficulty |
| P2P DoS | Partial | inherits Core; RandomX light-verify ≈ ms/header (256 MB cache) | Header-flood CPU cost of RandomX verify; bandwidth limits |
| Memory management | Reviewed | RandomX dataset 2.3 GB (mine) / 256 MB cache (verify); miner rebuilds only on seed change (`minercontroller.cpp:166`) | Long-run fragmentation; dataset lifetime on epoch change |
| Thread safety | Reviewed | miner uses `std::atomic` stop flag + thread join in dtor (`minercontroller.cpp:28-31,42-48`) | Qt signal/slot across the mining thread |
| RPC security | Reviewed-OK | localhost-bound; public read-only API is a method allowlist (`orenvium-api.py` WHITELIST) | API input validators per method |
| Wallet security | Reviewed-OK | unchanged Core wallet (descriptor/SQLite, `EncryptWallet`); `createfounder` reads passphrase with echo off, encrypts before derive | Air-gapped founder-key workflow |
| Distribution package | Reviewed-OK | no keys/cookies/datadirs in packages; `SHA256SUMS.txt` + `SBOM.txt`; same commit both OS | Reproducible-build bit-for-bit confirmation |
| Mainnet bootstrap | Reviewed-OK | isolated 2-node dry-run: `-maxtipage` exits IBD, block 1 mined with founder 2,000,000→pinned script, node2 validated, verifychain true | Public seed reachability + decentralisation (below) |

## Launch risks to prioritise (user-flagged)
1. **Low launch hashrate + easy initial difficulty.** powLimit ~2^240 and LWMA
   starting easy means early blocks are cheap. A single actor with modest CPU
   could mine many early blocks / attempt early reorgs until difficulty ramps.
   Mitigations to evaluate: a higher launch difficulty, more seed nodes online at
   genesis, and public communication of the ramp. **Open for the auditor.**
2. **Fast blocks (120 s) + LWMA timestamp sensitivity.** Model timestamp-based
   difficulty manipulation within MTP/FTL bounds.
3. **Seed centralisation.** DNS seeds currently resolve to one node
   (`213.238.170.209`). Add multiple independent seed nodes before public mainnet
   so the network does not depend on one server.

## What the auditor receives
- Source at the commit above (GitHub `orenvium/orenvium`, branch merged to `master`).
- `feature_orenvium*.py` (4 suites, all pass) + this package.
- Consensus deltas localised to: `pow.cpp` (LWMA), `validation.cpp` (subsidy/founder),
  `kernel/chainparams.cpp` (params/lock), `crypto/randomx_*` (PoW), `consensus/amount.h` (cap).

## Not done (must precede public mainnet)
- Independent third-party audit (this file does not substitute for it).
- Sanitizer/fuzz campaign (ASan/UBSan/TSan, libFuzzer) over the RandomX and LWMA paths.
- Reproducible-build bit-for-bit cross-verification by a third party.
