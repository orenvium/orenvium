# Orenvium Wallet Guide

## English

### Wallet types
- **Orenvium Core (GUI)** — full-node desktop wallet (send, receive, history, mining).
- **orenvium-cli** — RPC control of a running node's wallet.
- **orenvium-wallet** — offline wallet tool (create/inspect/dump, plus
  `createfounder` for an encrypted offline wallet + first address).

### Create & encrypt (GUI)
1. Open Orenvium Core, create a new wallet, and set a strong passphrase.
2. Write down the passphrase and store it separately. A lost passphrase means
   lost funds — there is no recovery service.

### Receive / send
- **Receive:** copy a fresh address from the Receive tab (native SegWit, `orvm1…`).
- **Send:** paste the recipient address, enter the amount, review the fee, confirm.

### Backup & recovery
- **Backup:** copy the entire wallet folder (the encrypted `wallet.dat` and its
  directory) to at least two offline media. Keep the passphrase separate.
- **Recover:** place the backup where the node expects wallets and load it, or use
  `orenvium-wallet info` to inspect it offline.

### Offline founder-style wallet (advanced)
`orenvium-wallet -chain=main -datadir=<dir> -wallet=<name> createfounder` creates
an encrypted descriptor (SQLite) wallet entirely offline and prints its first
`orvm1…` address. The passphrase is read from the console with echo off (never
from the command line), confirmed, and the wallet is encrypted before the address
is derived. No private key is ever exported or printed.

### Address format
Orenvium uses Bech32 native SegWit addresses with HRP `orvm` (mainnet), `torvm`
(testnet), `rorvm` (regtest). Legacy `signmessage` does not work for P2WPKH;
prove ownership with a signed PSBT instead.

---

## Türkçe

### Cüzdan türleri
- **Orenvium Core (GUI)** — tam düğümlü masaüstü cüzdan (gönder/al/geçmiş/madencilik).
- **orenvium-cli** — çalışan düğümün cüzdanının RPC kontrolü.
- **orenvium-wallet** — çevrimdışı cüzdan aracı (oluştur/incele/dump + şifreli
  çevrimdışı cüzdan ve ilk adres için `createfounder`).

### Oluştur & şifrele (GUI)
1. Orenvium Core'u açın, yeni cüzdan oluşturun ve güçlü bir parola belirleyin.
2. Parolayı yazıp ayrı saklayın. Kayıp parola = kayıp fon; kurtarma servisi yoktur.

### Al / gönder
- **Al:** Al sekmesinden yeni bir adres kopyalayın (native SegWit, `orvm1…`).
- **Gönder:** alıcı adresini yapıştırın, tutarı girin, ücreti gözden geçirin, onaylayın.

### Yedek & kurtarma
- **Yedek:** tüm cüzdan klasörünü (şifreli `wallet.dat` ve dizini) en az iki
  çevrimdışı ortama kopyalayın. Parolayı ayrı tutun.
- **Kurtarma:** yedeği düğümün cüzdan dizinine koyup yükleyin veya çevrimdışı
  incelemek için `orenvium-wallet info` kullanın.

### Çevrimdışı kurucu-tipi cüzdan (ileri)
`orenvium-wallet -chain=main -datadir=<dir> -wallet=<ad> createfounder` tamamen
çevrimdışı, şifreli descriptor (SQLite) cüzdanı oluşturur ve ilk `orvm1…` adresini
basar. Parola konsoldan yankısız okunur (komut satırına yazılmaz), doğrulanır ve
adres türetilmeden önce cüzdan şifrelenir. Özel anahtar asla dışa aktarılmaz/basılmaz.

### Adres biçimi
Orenvium, HRP `orvm` (mainnet) / `torvm` (testnet) / `rorvm` (regtest) ile Bech32
native SegWit adresleri kullanır. P2WPKH için eski `signmessage` çalışmaz; sahipliği
imzalı bir PSBT ile kanıtlayın.
