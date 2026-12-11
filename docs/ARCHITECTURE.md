# Orenvium Architecture

## English

### Overview
Orenvium is a Bitcoin Core v29.5 fork with an independent genesis, network, and
RandomX Proof of Work. It keeps Bitcoin's proven UTXO ledger, validation engine,
P2P stack, and wallet, and replaces the PoW, difficulty algorithm, economics,
and network identity.

### Components
- **orenviumd** — full node daemon (validation, P2P, mempool, RPC).
- **orenvium-cli** — command-line RPC client.
- **orenvium-qt** — desktop GUI wallet with a one-click Mining tab.
- **orenvium-wallet** — offline wallet tool (incl. `createfounder`).
- **orenvium-miner** — standalone RandomX CPU miner.

### Network identity
| | Mainnet | Testnet | Regtest |
|---|---|---|---|
| Bech32 HRP | `orvm` | `torvm` | `rorvm` |
| P2P magic | `ORVM` (0x4f52564d) | distinct | distinct |
| Default P2P port | 9833 | distinct | distinct |
| Genesis | `261a0927…64bc35ec` | independent | independent |

Orenvium shares no genesis, magic, or seeds with Bitcoin, so the two networks
cannot peer or cross-replay.

### Key custom source
- `src/crypto/randomx_pow.{cpp,h}` — RandomX hash wrapper, epoch seed, cached verifier.
- `src/crypto/randomx_miner.{cpp,h}` — internal/standalone miner grind.
- `src/pow.cpp` — LWMA retarget + RandomX PoW check.
- `src/validation.cpp` — `GetFounderPayout`, founder-output enforcement in `ConnectBlock`.
- `src/consensus/params.h` — `nFounderAllocation`, `nFounderAllocationHeight`, `founderScript`.
- `src/kernel/chainparams.cpp` — per-network params, genesis, HRP, magic, launch lock.
- `src/init.cpp` — mainnet launch lock gate.

### Infrastructure
A public read-only API and a block explorer are served behind nginx, sourced
from a real node. A testnet node runs today; the mainnet node starts only after
activation. The network is designed so independent nodes peer directly with each
other and do not depend on any single server.

---

## Türkçe

### Genel bakış
Orenvium; bağımsız genesis, ağ ve RandomX PoW içeren bir Bitcoin Core v29.5
fork'udur. Bitcoin'in kanıtlanmış UTXO defterini, doğrulama motorunu, P2P
yığınını ve cüzdanını korur; PoW, zorluk algoritması, ekonomi ve ağ kimliğini
değiştirir.

### Bileşenler
- **orenviumd** — tam düğüm (doğrulama, P2P, mempool, RPC).
- **orenvium-cli** — komut satırı RPC istemcisi.
- **orenvium-qt** — tek tıkla Madencilik sekmeli masaüstü GUI cüzdan.
- **orenvium-wallet** — çevrimdışı cüzdan aracı (`createfounder` dahil).
- **orenvium-miner** — bağımsız RandomX CPU madencisi.

### Ağ kimliği
Mainnet HRP `orvm`, magic `ORVM`, port 9833, genesis `261a0927…64bc35ec`.
Testnet `torvm`, regtest `rorvm`. Orenvium, Bitcoin ile genesis/magic/seed
paylaşmaz; iki ağ eşleşemez.

### Önemli özel kaynak
Yukarıdaki İngilizce listedeki dosyalar (randomx_pow, randomx_miner, pow.cpp,
validation.cpp, consensus/params.h, chainparams.cpp, init.cpp) Orenvium'a özgü
değişiklikleri içerir.

### Altyapı
Gerçek bir düğümden beslenen herkese açık salt-okunur API ve blok gezgini nginx
arkasında sunulur. Bugün bir testnet düğümü çalışır; mainnet düğümü yalnızca
aktivasyondan sonra başlar. Ağ, bağımsız düğümlerin doğrudan birbirleriyle
eşleşeceği ve tek bir sunucuya bağımlı olmayacağı şekilde tasarlanmıştır.
