# Orenvium Mining Guide

Orenvium uses **RandomX**, a CPU-friendly, ASIC-resistant Proof of Work. Any
modern CPU can mine. There is no SHA-256d fallback and no special hardware.

> Mainnet is not live yet. Until activation, mine on **testnet** to practice.

## English

### Option A — Desktop GUI (one click)
1. Download **Orenvium Core (GUI)** for Windows or Linux from the Downloads page.
2. Open it and let it sync to the current chain tip.
3. Go to the **Mining** tab, choose the number of CPU threads, and click **Start**.
4. The tab shows your real hashrate and any blocks you find. Rewards are paid to
   your wallet's receive address. Click **Stop** to stop.

### Option B — Standalone miner
```
# testnet example (replace host/credentials as needed)
orenvium-miner --rpc=127.0.0.1:TESTNET_RPC_PORT --user=USER --pass=PASS --threads=4 --address=<your ORVM address>
```
The miner requests work from your node, grinds RandomX, and submits solved blocks.

### Notes
- **Full vs light RandomX:** mining uses the fast full-dataset mode; verification
  uses light mode. Both produce identical hashes.
- New block arrives → current work is cancelled and restarted on the new tip.
- Reward at height *h* = `20 / 2^floor(h / 525000)` ORVM, plus transaction fees.
- Coinbase rewards mature after 100 blocks before they are spendable.
- The UI never shows fabricated hashrate, earnings, or block counts.

---

## Türkçe

Orenvium, CPU-dostu ve ASIC'e dirençli **RandomX** PoW kullanır. Her modern CPU
madencilik yapabilir. SHA-256d yedeği ve özel donanım yoktur.

> Mainnet henüz yayında değil. Aktivasyona kadar pratik için **testnet**'te kazın.

### Seçenek A — Masaüstü GUI (tek tık)
1. İndirmeler sayfasından Windows/Linux için **Orenvium Core (GUI)** indirin.
2. Açın ve zincir ucuna senkron olmasını bekleyin.
3. **Madencilik** sekmesinde iş parçacığı sayısını seçip **Başlat**'a tıklayın.
4. Sekme gerçek hashrate'inizi ve bulduğunuz blokları gösterir. Ödüller
   cüzdanınızın alıcı adresine ödenir. **Durdur** ile durdurun.

### Seçenek B — Bağımsız madenci
Yukarıdaki `orenvium-miner` komutunu kullanın (host/kimlik bilgilerini kendinize
göre değiştirin). Madenci düğümünüzden iş alır, RandomX üretir ve çözülen blokları
gönderir.

### Notlar
- **Full vs light RandomX:** madencilik hızlı full-dataset modunu, doğrulama light
  modunu kullanır; ikisi aynı hash'i üretir.
- Yeni blok gelince mevcut iş iptal edilip yeni uçta yeniden başlar.
- Yükseklik *h*'de ödül = `20 / 2^floor(h / 525000)` ORVM + işlem ücretleri.
- Coinbase ödülleri harcanabilmeden önce 100 blok olgunlaşır.
- Arayüz asla sahte hashrate, kazanç veya blok sayısı göstermez.
