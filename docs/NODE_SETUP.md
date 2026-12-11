# Orenvium Node Setup

## English

### Requirements
- Linux (x86-64) or Windows; 2+ CPU cores, 2+ GB RAM, modest disk (the chain is young).
- Open the P2P port so peers can reach you (mainnet 9833; testnet uses its own port).

### Run a full node (Linux)
```
# testnet today; mainnet starts only after activation
orenviumd -testnet -daemon
orenvium-cli -testnet getblockchaininfo
```
Config file `orenvium.conf` (in the data directory):
```
server=1
rpcuser=CHOOSE_A_USER
rpcpassword=CHOOSE_A_STRONG_PASSWORD
rpcbind=127.0.0.1          # keep RPC local
rpcallowip=127.0.0.1
listen=1                   # accept inbound P2P peers
# mainnet P2P port is 9833; open it in your firewall for inbound peers
```
> Never expose RPC (port) to the public internet. Only the P2P port should be
> reachable from outside.

### Seed node
A seed node is an always-on full node with a stable address and an open P2P port,
advertised so new nodes can find peers. Run a normal full node with `listen=1`,
open the P2P port, and share its address. The network is designed so independent
nodes peer directly with each other and do not depend on any single server.

### Service & health (Linux, systemd)
- Run under systemd with `Restart=on-failure` for automatic restart.
- Health check: `orenvium-cli getblockchaininfo` (returns current height) and
  `getpeerinfo` (peer count). Alert if height stalls or peers drop to zero.
- Rotate `debug.log` with `logrotate`; never log secrets.

---

## Türkçe

### Gereksinimler
- Linux (x86-64) veya Windows; 2+ CPU çekirdeği, 2+ GB RAM, az disk (zincir genç).
- Eşlerin size ulaşması için P2P portunu açın (mainnet 9833; testnet kendi portu).

### Tam düğüm çalıştırma (Linux)
Yukarıdaki `orenviumd -testnet -daemon` komutunu kullanın; `orenvium.conf` örneği
yukarıdadır. **RPC'yi asla halka açık internete açmayın** — yalnızca P2P portu
dışarıdan erişilebilir olmalı.

### Seed node
Seed node; sabit adresli, P2P portu açık, sürekli çalışan bir tam düğümdür ve yeni
düğümlerin eş bulması için duyurulur. `listen=1` ile normal bir tam düğüm çalıştırın,
P2P portunu açın ve adresini paylaşın. Ağ, bağımsız düğümlerin doğrudan eşleşeceği
ve tek bir sunucuya bağımlı olmayacağı şekilde tasarlanmıştır.

### Servis & sağlık (Linux, systemd)
- `Restart=on-failure` ile systemd altında çalıştırın (otomatik yeniden başlatma).
- Sağlık kontrolü: `orenvium-cli getblockchaininfo` (yükseklik) ve `getpeerinfo`
  (eş sayısı). Yükseklik takılırsa veya eş sayısı sıfırlanırsa uyarı verin.
- `debug.log`'u `logrotate` ile döndürün; sırları asla loglamayın.
