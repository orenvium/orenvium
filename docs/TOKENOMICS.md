# Orenvium Tokenomics

## English

### Supply
| Item | Value |
|------|-------|
| Hard cap (consensus) | 23,000,000 ORVM |
| Founder allocation | 2,000,000 ORVM (one-time, block 1) |
| Nominal mining supply | 21,000,000 ORVM |
| Actual mined supply | 20,999,999.93175 ORVM |
| **Actual maximum supply** | **22,999,999.93175 ORVM** |
| Decimals | 8 (1 ORVM = 100,000,000 base units) |

The actual mined supply is marginally below the nominal 21,000,000 because the
block subsidy is halved with integer truncation (identical to Bitcoin). Total
supply therefore never reaches, and never exceeds, the 23,000,000 cap.

### Emission schedule
- Initial reward: **20 ORVM** per block.
- Halving every **525,000 blocks** (~2 years at 120-second blocks).
- Reward reaches 0 after 31 halvings.

| Epoch | Blocks | Reward (ORVM) |
|------:|--------|---------------|
| 1 | 0–524,999 | 20 |
| 2 | 525,000–1,049,999 | 10 |
| 3 | … | 5 |
| 4 | … | 2.5 |
| … | … | halves each epoch |

### Founder allocation (transparent)
- **2,000,000 ORVM**, created once in the **block-1 coinbase** as a dedicated
  output to the founder's consensus-fixed P2WPKH script.
- Enforced by every node (`validation.cpp` `GetFounderPayout` + `ConnectBlock`);
  a block 1 that omits or redirects it is invalid network-wide.
- **No** admin mint, **no** later founder payout, **no** hidden allocation,
  **no** pre-sale, **no** ICO. Standard coinbase maturity applies.
- Founder address (mainnet): `orvm1q79xcz4z8ulspp4xr5a0ys06chyzuz4yveg6vl6`.

### Fees
Transaction fees are paid to the miner of the block that includes the
transaction. No portion of fees is diverted to the founder or any treasury.

---

## Türkçe

### Arz
| Kalem | Değer |
|------|-------|
| Sabit tavan (konsensüs) | 23.000.000 ORVM |
| Kurucu tahsisi | 2.000.000 ORVM (tek seferlik, blok 1) |
| Nominal madencilik arzı | 21.000.000 ORVM |
| Fiili madencilik arzı | 20.999.999,93175 ORVM |
| **Fiili maksimum arz** | **22.999.999,93175 ORVM** |
| Ondalık | 8 (1 ORVM = 100.000.000 birim) |

Fiili madencilik arzı, blok ödülünün tam-sayı kırpmasıyla yarılanması nedeniyle
nominal 21.000.000'un hafif altındadır (Bitcoin ile aynı). Toplam arz bu nedenle
23.000.000 tavanına ulaşmaz ve onu aşmaz.

### Emisyon planı
- Başlangıç ödülü: blok başına **20 ORVM**.
- Her **525.000 blokta** yarılanma (~120 sn blokta ~2 yıl).
- Ödül 31 yarılanmadan sonra 0'a ulaşır.

### Kurucu tahsisi (şeffaf)
- **2.000.000 ORVM**, yalnızca **blok-1 coinbase'inde**, kurucunun konsensüsle
  sabit P2WPKH script'ine ayrı bir çıktı olarak oluşturulur.
- Her düğümce zorlanır; atlayan/yönlendiren blok-1 ağ genelinde geçersizdir.
- Yönetici mint **yok**, sonraki kurucu ödemesi **yok**, gizli tahsis **yok**,
  ön satış/ICO **yok**. Standart coinbase olgunlaşması geçerlidir.
- Kurucu adresi (mainnet): `orvm1q79xcz4z8ulspp4xr5a0ys06chyzuz4yveg6vl6`.

### Ücretler
İşlem ücretleri, işlemi içeren bloğun madencisine ödenir. Ücretlerin hiçbir
kısmı kurucuya veya bir hazineye aktarılmaz.
