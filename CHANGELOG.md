# Changelog

All notable changes to Orenvium are documented in this file. Dates are in
UTC. Versioning will follow semantic versioning once mainnet is released.

## [Unreleased]

### Changed
- GUI: user-facing strings and the currency unit are rebranded to Orenvium
  (ORVM / mORVM / µORVM / oren). The BIP21 `bitcoin:` URI scheme and all
  Bitcoin Core copyright and license attributions are preserved.
- Documentation: added `LICENSE`, `CHANGELOG.md`, and Orenvium-specific
  `SECURITY.md` and `CONTRIBUTING.md`.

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
