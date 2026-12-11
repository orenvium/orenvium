# Changelog

All notable changes to Orenvium are documented in this file. Dates are in
UTC. Versioning will follow semantic versioning once mainnet is released.

## [Unreleased]

### Added
- `bitcoin-wallet createfounder`: offline command that creates an encrypted
  descriptor (SQLite) wallet and prints its first receive address with no
  node/P2P/RPC, for generating the mainnet founder address on an air-gapped
  machine. The passphrase is read from the console with echo disabled (never
  from argv), confirmed, and the wallet is encrypted before the address is
  derived; it reuses Core's `EncryptWallet`/`GetNewDestination` (no new crypto)
  and is built with `-DBUILD_WALLET_TOOL=ON`.

### Changed
- Consensus: the mainnet founder allocation is pinned to the finalized founder
  address `orvm1q79xcz4z8ulspp4xr5a0ys06chyzuz4yveg6vl6` (2,000,000 ORVM, block-1
  coinbase only). Genesis (block 0) is unchanged; mainnet remains launch-locked
  until the independent audit completes — pinning the address does not unlock it.
- GUI: user-facing strings and the currency unit are rebranded to Orenvium
  (ORVM / mORVM / µORVM / oren). The BIP21 payment URI scheme is now `orenvium:` (replacing `bitcoin:`),
  matching the independent chain, and registered at the OS level (Windows installer URL protocol, macOS URL type). All Bitcoin Core copyright and license
  attributions are preserved.
- Documentation: added `LICENSE`, `CHANGELOG.md`, and Orenvium-specific
  `SECURITY.md` and `CONTRIBUTING.md`.
- GUI miner: mine to a fresh address per block (multi-wallet aware); the RandomX
  dataset is rebuilt only when the epoch seed changes (fixes the repeated
  "Preparing dataset" message and periodic 0 H/s dips); previously-silent
  `getblocktemplate`/`submitblock` errors are surfaced to the user; conservative
  default thread count (cores/2).
- GUI: Turkish translation of the mining page and miner messages (MiningPage +
  MinerController); English and Turkish both ship.
- Build: platform-aware RandomX linking via CMake, overridable with
  `-DORVM_RANDOMX_DIR`; one tracked config builds Windows and Linux. Linux
  binaries are hardened with a non-executable stack (permanent `noexecstack`).
- Network: DNS seeds use the project domain `orenvium.com` (`seed.`,
  `testnet-seed.`, `testnet4-seed.`), DNS-only (not proxied).
- Distribution: reproducible Windows x64 and Linux x86_64 packages from a single
  source commit, with `SHA256SUMS.txt`, `SBOM.txt`, `SIGNING.md`, and release
  notes. Published as release candidates (rc1 → rc4); mainnet stays launch-locked.

## [0.1.0-testnet] — 2026-12-10

First public testnet release.

### Added
- Independent RandomX proof-of-work consensus (CPU mining), with full-dataset
  and light verification producing identical hashes and no SHA-256d fallback.
- LWMA per-block difficulty adjustment; 120-second target block time.
- Consensus-enforced economics: 23,000,000 ORVM hard cap, 20 ORVM initial
  reward, halving every 525,000 blocks, 8 decimals, UTXO accounting.
- One-time, consensus-validated 2,000,000 ORVM founder allocation created only
  in block 1 (separate coinbase output, not reproducible at any other height).
- Independent P2P network and genesis block; no connection to Bitcoin.
- Orenvium Core desktop wallet (Qt) with a one-click Mining tab (no terminal
  required) and the standalone `orenvium-miner` (Windows and Linux).
- Mainnet launch guard: the daemon and GUI refuse to start on mainnet until the
  mandatory checks and independent audit are complete.
- Read-only public API and blockchain explorer sourced from a real node.
- Windows installer and portable builds, Linux tarball, with SHA256SUMS.

### Security
- Functional test suite covering RandomX consensus, founder-allocation
  enforcement, supply cap, reward/halving schedule, invalid-block rejection,
  P2P sync, and testnet/mainnet isolation.

[Unreleased]: https://github.com/orenvium/orenvium/compare/v0.1.0-testnet...HEAD
[0.1.0-testnet]: https://github.com/orenvium/orenvium/releases/tag/v0.1.0-testnet
