# Orenvium Documentation

Official documentation for **Orenvium (ORVM)** — an independent, open-source
Layer 1 Proof-of-Work blockchain using RandomX and decentralized CPU mining.

> This `docs/` folder is Orenvium-specific. The upstream Bitcoin Core developer
> notes remain under [`../doc/`](../doc) and their copyright/license attributions
> are preserved (MIT). Orenvium is a fork of Bitcoin Core v29.5.

## Status (honest)
- **Network phase:** public **testnet**. Mainnet is **not live yet**.
- **Mainnet launch lock:** the daemon/GUI refuse to start on mainnet
  (`m_launch_locked`) until the launch conditions are met.
- **Independent security audit:** **not yet performed.** Nothing here has been
  audited by an external firm. See [SECURITY.md](SECURITY.md).

## Index
| Document | Description |
|----------|-------------|
| [WHITEPAPER.md](WHITEPAPER.md) | Vision, design, economics |
| [TOKENOMICS.md](TOKENOMICS.md) | Supply, emission, founder allocation |
| [ARCHITECTURE.md](ARCHITECTURE.md) | System & network architecture |
| [CONSENSUS.md](CONSENSUS.md) | Consensus rules & parameters |
| [MINING_GUIDE.md](MINING_GUIDE.md) | How to mine ORVM (CPU/RandomX) |
| [WALLET_GUIDE.md](WALLET_GUIDE.md) | Create, encrypt, back up, send/receive |
| [NODE_SETUP.md](NODE_SETUP.md) | Run a full node / seed node |
| [RPC_API.md](RPC_API.md) | Read-only public API & RPC reference |
| [EXCHANGE_INTEGRATION.md](EXCHANGE_INTEGRATION.md) | Listing & integration guide |
| [SECURITY.md](SECURITY.md) | Security policy & disclosure |
| [FAQ.md](FAQ.md) | Frequently asked questions |

## Key parameters
| | |
|---|---|
| Name / ticker | Orenvium / ORVM |
| Max supply | 23,000,000 ORVM |
| Founder allocation | 2,000,000 ORVM (block 1 coinbase, one-time) |
| Nominal mining supply | 21,000,000 ORVM |
| Initial block reward | 20 ORVM |
| Halving interval | 525,000 blocks (~2 years @ 120 s) |
| Target block time | 120 seconds |
| PoW | RandomX (CPU), no SHA-256d fallback |
| Difficulty | LWMA (per-block) |
| Decimals | 8 |
| Model | UTXO, independent Layer 1 |

---

## Türkçe

**Orenvium (ORVM)** resmi dokümantasyonu — RandomX ve merkeziyetsiz CPU madenciliği
kullanan bağımsız, açık kaynak Layer 1 Proof-of-Work blockchain.

> Bu `docs/` klasörü Orenvium'a özeldir. Bitcoin Core geliştirici notları
> [`../doc/`](../doc) altında korunur; telif/lisans atıfları (MIT) saklanır.
> Orenvium, Bitcoin Core v29.5'in bir fork'udur.

### Durum (dürüst)
- **Ağ aşaması:** herkese açık **testnet**. Mainnet **henüz yayında değil**.
- **Mainnet yayın kilidi:** düğüm/GUI, koşullar sağlanana kadar mainnet'te
  başlamayı reddeder (`m_launch_locked`).
- **Bağımsız güvenlik denetimi:** **henüz yapılmadı.** Buradaki hiçbir şey harici
  bir firma tarafından denetlenmedi. Bkz. [SECURITY.md](SECURITY.md).

Belge dizini için yukarıdaki tabloya bakın; her belge İngilizce ve Türkçe bölüm içerir.
