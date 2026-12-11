Orenvium (ORVM)
===============

Orenvium is an independent Layer‑1 **proof‑of‑work** cryptocurrency secured by the
**RandomX** CPU‑friendly mining algorithm. It is a fork of [Bitcoin Core](https://github.com/bitcoin/bitcoin)
and preserves Bitcoin Core's full history and MIT license (see [COPYING](COPYING)).

> ⚠️ **Pre‑release / testnet.** This software currently targets the Orenvium
> **test network**. Testnet coins have no value and the network may be reset.
> Mainnet is **launch‑blocked** in every build until the founder address is
> finalised and an independent security audit is complete — the node refuses to
> start on mainnet until then.

What is Orenvium?
-----------------

- **Ticker:** ORVM · **Decimals:** 8
- **Max supply:** 23,000,000 ORVM (hard cap)
  - ~21,000,000 ORVM mined over time
  - 2,000,000 ORVM one‑time **founder allocation** at block 1 — consensus‑validated,
    a separate coinbase output, no timelock, no governance power, not reproducible.
    Fully transparent; see [docs/](docs/).
- **Proof of work:** RandomX (CPU mining; no ASIC/pool centralisation advantage)
- **Block time:** 120 seconds · **Initial reward:** 20 ORVM · **Halving:** every 525,000 blocks
- **Difficulty:** LWMA‑1 per‑block retarget (stable under rapid hashrate change)
- No ICO, no pre‑sale, no admin‑mint, no master key, no coin freezing.

Desktop wallet & one‑click mining
---------------------------------

**Orenvium Core** (`orenvium-qt`) is a desktop wallet with a built‑in **Mining**
tab: choose your CPU threads, press **Start**, and mine to your own wallet with
live hashrate, CPU usage, blocks found and rewards. No terminal or Python needed.
Headless miners can mine through the node's RPC (`getblocktemplate` / `submitblock`)
with `orenviumd`; there is no separate miner binary.

Downloads
---------

See [**Releases**](https://github.com/orenvium/orenvium/releases) for Windows and
Linux packages (clearly labelled testnet); the latest is **v1.0.0-rc4**. Each
release ships `SHA256SUMS.txt`, an `SBOM.txt`, and `SIGNING.md` (GPG verification
procedure). Builds are **unsigned** until a maintainer `SHA256SUMS.txt.asc` is
attached — always verify checksums before use.

Building from source
--------------------

Standard Bitcoin Core build system (CMake). See [doc/build-unix.md](doc/build-unix.md),
[doc/build-windows-msvc.md](doc/build-windows-msvc.md) and [doc/build-osx.md](doc/build-osx.md).
RandomX (tevador/RandomX v1.2.1) is required; see [docs/](docs/) for Orenvium‑specific notes.

Networks
--------

`-testnet` (default for pre‑release) · `-regtest` (local testing) · mainnet (launch‑blocked).

Security
--------

Please report vulnerabilities privately — see [SECURITY.md](SECURITY.md).
No security audit has been completed yet; do not rely on this software for value.

License & attribution
---------------------

Released under the MIT license. Orenvium is derived from Bitcoin Core; all
upstream copyrights and the project history are retained. This project is not
affiliated with or endorsed by Bitcoin Core or bitcoincore.org.

No price, return, or profit is promised. Nothing here is financial advice.
