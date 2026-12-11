# Orenvium Consensus Specification

## English

### Parameters (mainnet)
| Rule | Value |
|------|-------|
| PoW | RandomX (CPU), no SHA-256d fallback |
| RandomX epoch | 2048 blocks; seed lag 64 |
| Difficulty | LWMA, window 90 |
| Target spacing | 120 seconds |
| PoW limit | `0000ffff…` (compact) |
| Halving interval | 525,000 blocks |
| Initial subsidy | 20 ORVM |
| Max money | 23,000,000 ORVM |
| Founder allocation | 2,000,000 ORVM at height 1 |
| Coinbase maturity | 100 blocks (standard) |
| SegWit / Taproot | active from genesis |
| Genesis hash | `261a0927665c01fcb40f6e8b34ec08f1c74a0e617cb7bb2d7ca8e07b64bc35ec` |

### Block validation
A block is valid only if, in addition to all inherited Bitcoin Core rules:
1. Its header satisfies the **RandomX** PoW for the epoch seed (light and full
   verification produce identical results); there is no SHA-256d path.
2. Difficulty matches the **LWMA** retarget for the previous window.
3. The coinbase pays no more than `fees + subsidy(height) + founderPayout(height)`.
4. At **height 1** the coinbase contains exactly one output of exactly
   **2,000,000 ORVM** to the consensus `founderScript`; otherwise `bad-cb-founder`.
5. No block other than height 1 may create the founder allocation
   (`GetFounderPayout` returns 0 elsewhere).

### Founder payout (reference)
```
GetFounderPayout(height):
  if nFounderAllocation > 0 and height == nFounderAllocationHeight:  # height 1
      return nFounderAllocation                                      # 2,000,000 ORVM
  return 0
```
The genesis block (height 0) is unchanged by the founder rule; `hashGenesisBlock`
is unaffected because the allocation is a block-1 coinbase rule, not a genesis output.

### Supply bound
Σ mined (31 halvings, integer-truncated) = 20,999,999.93175 ORVM; + 2,000,000
founder = 22,999,999.93175 ORVM < 23,000,000 cap. `MoneyRange` rejects any value
outside `[0, MAX_MONEY]`.

### Network separation
Mainnet/testnet/regtest use distinct genesis, magic, HRP, and ports; mainnet
additionally refuses to start while `m_launch_locked` is true.

---

## Türkçe

### Parametreler (mainnet)
PoW: RandomX (CPU), SHA-256d yedeği yok. RandomX epoch 2048 blok, seed lag 64.
Zorluk: LWMA, pencere 90. Hedef aralık 120 sn. Yarılanma 525.000 blok. Başlangıç
ödülü 20 ORVM. Maksimum para 23.000.000 ORVM. Kurucu tahsisi: yükseklik 1'de
2.000.000 ORVM. Coinbase olgunlaşması 100 blok. SegWit/Taproot genesis'ten etkin.
Genesis: `261a0927…64bc35ec`.

### Blok doğrulama
Devralınan tüm Bitcoin Core kurallarına ek olarak bir blok yalnızca şu durumlarda
geçerlidir:
1. Başlık, epoch seed'i için **RandomX** PoW'u sağlar (light ve full doğrulama
   aynı sonucu verir); SHA-256d yolu yoktur.
2. Zorluk, önceki pencerenin **LWMA** yeniden hedeflemesiyle uyumludur.
3. Coinbase, `ücretler + ödül(yükseklik) + kuruculardan(yükseklik)` değerini aşmaz.
4. **Yükseklik 1'de** coinbase, konsensüs `founderScript`'ine tam **2.000.000 ORVM**
   tutarında tam bir çıktı içerir; aksi halde `bad-cb-founder`.
5. Yükseklik 1 dışındaki hiçbir blok kurucu tahsisini oluşturamaz.

### Arz sınırı
Σ madencilik (31 yarılanma, tam-sayı kırpmalı) = 20.999.999,93175 ORVM; +
2.000.000 kurucu = 22.999.999,93175 ORVM < 23.000.000 tavan.

### Ağ ayrımı
Mainnet/testnet/regtest farklı genesis, magic, HRP ve port kullanır; mainnet ek
olarak `m_launch_locked` true iken başlamayı reddeder.
