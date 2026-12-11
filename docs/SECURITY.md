# Orenvium Security Policy

See also the repository root [`../SECURITY.md`](../SECURITY.md).

## English

### Audit status (honest)
Orenvium has **not** undergone an independent professional security audit. No
part of this project should be described as "audited." Self-review by the
maintainers is **not** a substitute for an external audit. Mainnet remains
launch-locked (`m_launch_locked`) until an independent audit and the other launch
conditions are complete.

### Reporting a vulnerability
Report security issues **privately** — do not open a public issue. Use GitHub
private security advisories on https://github.com/orenvium/orenvium, or the
contact listed in the repository root `SECURITY.md`. Please include a description,
affected component, reproduction steps, and impact. Allow reasonable time for a
fix before public disclosure.

### Scope of concern
- Consensus (RandomX PoW, LWMA, founder allocation, supply cap, genesis exception).
- Wallet (key generation, encryption, backup/restore, the `createfounder` tool).
- P2P, RPC exposure, and node/server configuration.
- Build and supply-chain integrity (dependency pinning, reproducible builds).

### Hardening already in place
- RPC binds to localhost by default; only the P2P port is intended to be public.
- The offline `createfounder` tool reads the passphrase with echo off, never from
  argv; encrypts before deriving the address; and removes a partially-created
  wallet on failure (no unencrypted seed left behind).
- Mainnet is gated by a launch lock independent of the founder address.

### User responsibilities
Protect your wallet passphrase and backups; a lost passphrase is unrecoverable.
Never share private keys, seeds, or wallet files. Verify download SHA256SUMS
before running binaries.

---

## Türkçe

### Denetim durumu (dürüst)
Orenvium **bağımsız profesyonel güvenlik denetiminden geçmedi.** Projenin hiçbir
kısmı "denetlenmiş" olarak tanımlanmamalıdır. Bakımcıların öz-incelemesi harici
denetimin **yerini tutmaz.** Mainnet; bağımsız denetim ve diğer lansman koşulları
tamamlanana kadar launch-locked (`m_launch_locked`) kalır.

### Güvenlik açığı bildirimi
Güvenlik sorunlarını **özel olarak** bildirin — herkese açık issue açmayın.
https://github.com/orenvium/orenvium üzerinde GitHub özel güvenlik danışmalarını
veya kök `SECURITY.md`'deki iletişimi kullanın. Açıklama, etkilenen bileşen,
yeniden üretim adımları ve etkiyi ekleyin. Kamuya açıklamadan önce düzeltme için
makul süre tanıyın.

### İlgi kapsamı
Konsensüs (RandomX, LWMA, kurucu tahsisi, arz tavanı, genesis istisnası), cüzdan
(anahtar üretimi, şifreleme, yedek/kurtarma, `createfounder`), P2P/RPC maruziyeti
ve düğüm/sunucu yapılandırması, derleme ve tedarik zinciri bütünlüğü.

### Mevcut sağlamlaştırma
- RPC varsayılan olarak localhost'a bağlanır; yalnızca P2P portu halka açık olmalı.
- `createfounder` parolayı yankısız okur (argv'ye yazmaz), adresten önce şifreler,
  hata halinde yarım cüzdanı siler (şifresiz tohum kalmaz).
- Mainnet, kurucu adresinden bağımsız bir yayın kilidiyle korunur.

### Kullanıcı sorumlulukları
Cüzdan parolanızı ve yedeklerinizi koruyun; kayıp parola kurtarılamaz. Özel
anahtar/seed/cüzdan dosyalarını asla paylaşmayın. Binary'leri çalıştırmadan önce
SHA256SUMS'u doğrulayın.
