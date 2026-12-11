# Orenvium Whitepaper

## English

### 1. Abstract
Orenvium (ORVM) is an independent, open-source Layer 1 blockchain secured by
RandomX Proof of Work and mined on ordinary CPUs. It is a fork of Bitcoin Core
v29.5 with an independent genesis, network, and economic policy, and no
connection to the Bitcoin network. Its goal is a durable, decentralized,
ASIC-resistant money network that anyone can run and mine without permission.

### 2. Motivation
Proof-of-Work mining has concentrated around specialized ASIC hardware. RandomX
is optimized for general-purpose CPUs, keeping block production accessible to
ordinary participants. Orenvium pairs RandomX with a predictable, capped
emission schedule and a transparent, consensus-enforced founder allocation.

### 3. Design overview
- **Consensus:** RandomX PoW (no SHA-256d fallback), LWMA per-block difficulty,
  120-second target block time.
- **Economics:** 23,000,000 ORVM hard cap; 20 ORVM initial reward halving every
  525,000 blocks; one-time 2,000,000 ORVM founder allocation paid only in the
  block-1 coinbase.
- **Model:** UTXO accounting, SegWit/Taproot enabled, 8 decimals.
- **Network:** independent P2P (mainnet magic `ORVM`, port 9833), independent
  genesis, Bech32 address prefix `orvm`.

### 4. Issuance
Mining issues ≈ 20,999,999.93 ORVM across 31 halving epochs (slightly below the
nominal 21,000,000 due to standard integer-truncation of the subsidy — the same
behavior as Bitcoin). Adding the 2,000,000 founder allocation, maximum supply is
22,999,999.93175 ORVM, below the 23,000,000 cap. There is no admin mint, no
hidden allocation, no pre-sale, and no ICO.

### 5. Founder allocation
2,000,000 ORVM is created once, as a dedicated output of the block-1 coinbase,
to a consensus-fixed P2WPKH script generated offline by the founder. Every node
rejects a block 1 that omits it or pays it elsewhere, and no other block may
reproduce it. Standard coinbase maturity applies.

### 6. Launch & security posture
Mainnet is gated by a launch lock that is independent of the founder address:
pinning the address does **not** unlock mainnet. The lock is lifted only in a
deliberate, signed release after the founder key's signing ability is verified
and an **independent** security audit is complete. As of this document, that
audit has **not** been performed and mainnet is not live.

### 7. Governance & disclaimers
Orenvium is experimental software provided under the MIT license with no
warranty. It is not investment advice. Running or mining it may carry legal and
regulatory obligations that differ by jurisdiction; operators are responsible
for their own compliance.

---

## Türkçe

### 1. Özet
Orenvium (ORVM), RandomX Proof of Work ile güvenlik sağlayan ve sıradan
CPU'larda madencilik yapılan bağımsız, açık kaynak bir Layer 1 blockchain'dir.
Bitcoin Core v29.5'in; bağımsız genesis, ağ ve ekonomik politikaya sahip bir
fork'udur ve Bitcoin ağıyla bağlantısı yoktur. Amacı; herkesin izinsiz
çalıştırıp madencilik yapabileceği, kalıcı, merkeziyetsiz, ASIC'e dirençli bir
para ağıdır.

### 2. Gerekçe
PoW madenciliği özel ASIC donanımında yoğunlaştı. RandomX genel amaçlı CPU'lar
için optimizedir ve blok üretimini sıradan katılımcılara açık tutar. Orenvium,
RandomX'i öngörülebilir ve tavanlı bir emisyon planıyla ve şeffaf, konsensüsle
zorlanan bir kurucu tahsisiyle birleştirir.

### 3. Tasarım özeti
- **Konsensüs:** RandomX PoW (SHA-256d yedeği yok), LWMA blok-başı zorluk, 120 sn
  hedef blok süresi.
- **Ekonomi:** 23.000.000 ORVM sabit tavan; 20 ORVM başlangıç ödülü, 525.000
  blokta yarılanma; yalnızca blok-1 coinbase'inde tek seferlik 2.000.000 ORVM
  kurucu tahsisi.
- **Model:** UTXO, SegWit/Taproot etkin, 8 ondalık.
- **Ağ:** bağımsız P2P (magic `ORVM`, port 9833), bağımsız genesis, Bech32 öneki `orvm`.

### 4. Arz
Madencilik 31 yarılanma döneminde ≈ 20.999.999,93 ORVM üretir (tam-sayı kırpması
nedeniyle nominal 21.000.000'un hafif altında — Bitcoin'deki ile aynı davranış).
2.000.000 kurucu tahsisiyle maksimum arz 22.999.999,93175 ORVM olup 23.000.000
tavanın altındadır. Yönetici mint, gizli tahsis, ön satış ve ICO yoktur.

### 5. Kurucu tahsisi
2.000.000 ORVM tek seferde, blok-1 coinbase'inin ayrı bir çıktısı olarak,
kurucunun çevrimdışı ürettiği konsensüsle sabit bir P2WPKH script'ine oluşturulur.
Her düğüm; bunu atlayan veya başka yere ödeyen blok-1'i reddeder ve başka hiçbir
blok bunu tekrarlayamaz. Standart coinbase olgunlaşması geçerlidir.

### 6. Lansman ve güvenlik duruşu
Mainnet, kurucu adresinden bağımsız bir yayın kilidiyle korunur: adresi pinlemek
mainnet'i **açmaz**. Kilit yalnızca; kurucu anahtarının imzalama yeteneği
doğrulandıktan ve **bağımsız** güvenlik denetimi tamamlandıktan sonra, bilinçli
ve imzalı bir sürümle kaldırılır. Bu belge itibarıyla bu denetim **yapılmadı** ve
mainnet yayında değildir.

### 7. Yönetişim ve sorumluluk reddi
Orenvium, MIT lisansıyla ve garantisiz sunulan deneysel bir yazılımdır. Yatırım
tavsiyesi değildir. Çalıştırmak veya madencilik yapmak yargı bölgesine göre
değişen hukuki ve düzenleyici yükümlülükler taşıyabilir; uyum operatörün
sorumluluğundadır.
