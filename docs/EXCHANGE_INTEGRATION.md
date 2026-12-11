# Orenvium Exchange Integration Guide

For exchanges and custodians evaluating a listing. Orenvium is a Bitcoin Core
v29.5 fork, so standard Bitcoin integration tooling applies with Orenvium's
network parameters.

> Mainnet is not live yet and no independent audit has been performed. This guide
> is for technical evaluation; it is not a listing solicitation and makes no
> listing promises.

## English

### Coin facts
| | |
|---|---|
| Name / ticker | Orenvium / ORVM |
| Decimals | 8 |
| Address format | Bech32 native SegWit, HRP `orvm` (e.g. `orvm1…`) |
| Max supply | 23,000,000 ORVM |
| Block time | 120 s target |
| PoW / difficulty | RandomX / LWMA |
| Default P2P port | 9833 (mainnet) |
| Genesis | `261a0927…64bc35ec` |

### Integration
- **Node:** run `orenviumd` as a full node; use JSON-RPC exactly as for Bitcoin Core.
- **Deposits:** derive native SegWit (`orvm1…`) addresses per user; watch via
  descriptors / `importdescriptors`; credit after sufficient confirmations.
- **Withdrawals:** standard wallet RPC (`send`, `sendtoaddress`); fee estimation
  via `estimatesmartfee`.
- **Address validation:** `validateaddress` / `getaddressinfo`; accept only
  `orvm1` Bech32 for mainnet.
- **Confirmations (suggested):** 10 for small amounts, 60+ for large, given the
  120-second block time and RandomX reorg characteristics.

### Resources
- Source & releases: https://github.com/orenvium/orenvium
- Explorer: https://orenvium.com/explorer/
- Public API: https://orenvium.com/api/
- Logos & brand: website `assets/` and repository.

### Compliance
Listing or custody of ORVM may carry legal/regulatory obligations that differ by
jurisdiction; each party is responsible for its own compliance. No fees or
payments are requested by the project for listing.

---

## Türkçe

Borsalar ve saklama kuruluşları için teknik değerlendirme kılavuzu. Orenvium bir
Bitcoin Core v29.5 fork'u olduğundan standart Bitcoin entegrasyon araçları
Orenvium ağ parametreleriyle geçerlidir.

> Mainnet henüz yayında değil ve bağımsız denetim yapılmadı. Bu kılavuz teknik
> değerlendirme içindir; listeleme talebi veya vaadi değildir.

### Coin bilgileri
Ad/sembol Orenvium/ORVM, 8 ondalık, Bech32 native SegWit (`orvm1…`), maks arz
23.000.000 ORVM, blok süresi 120 sn, RandomX/LWMA, P2P port 9833, genesis
`261a0927…64bc35ec`.

### Entegrasyon
- **Düğüm:** `orenviumd`'yi tam düğüm olarak çalıştırın; JSON-RPC'yi Bitcoin Core
  gibi kullanın.
- **Yatırma:** kullanıcı başına `orvm1…` adresleri türetin; descriptor ile izleyin;
  yeterli onaydan sonra kredilendirin.
- **Çekme:** standart cüzdan RPC (`send`, `sendtoaddress`); ücret için
  `estimatesmartfee`.
- **Adres doğrulama:** `validateaddress`/`getaddressinfo`; mainnet'te yalnızca
  `orvm1` Bech32 kabul edin.
- **Onaylar (önerilen):** küçük tutarlar 10, büyük tutarlar 60+.

### Kaynaklar & uyum
Kaynak/sürümler, Explorer, API ve logolar yukarıdaki bağlantılarda. ORVM
listeleme/saklama yargı bölgesine göre hukuki yükümlülükler taşıyabilir; uyum her
tarafın kendi sorumluluğundadır. Proje listeleme için ücret/ödeme talep etmez.
