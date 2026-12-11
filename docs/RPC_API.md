# Orenvium RPC & Public API

## English

### Node RPC
Orenvium exposes the standard Bitcoin Core JSON-RPC interface over `orenvium-cli`
or HTTP (default bind `127.0.0.1`). Common methods: `getblockchaininfo`,
`getblockcount`, `getbestblockhash`, `getblock`, `getblockhash`, `getblockheader`,
`getdifficulty`, `getmininginfo`, `getmempoolinfo`, `getrawtransaction`,
`gettxoutsetinfo`, plus the full wallet RPC set on a wallet-enabled node.

Authenticate with `rpcuser`/`rpcpassword` from `orenvium.conf`. **Keep RPC bound
to localhost; never expose it publicly.**

### Public read-only API
A hardened, read-only HTTP API is served behind nginx (rate-limited, no wallet or
mutating methods). Base URL: `https://orenvium.com/api/`.

| Endpoint | Returns |
|----------|---------|
| `GET /api/` | list of allowed methods |
| `GET /api/getblockchaininfo` | chain, height, difficulty |
| `GET /api/getblockcount` | current height |
| `GET /api/getbestblockhash` | tip hash |
| `GET /api/getblockhash/<height>` | block hash at height |
| `GET /api/getblock/<hash>` | block data |
| `GET /api/getblockheader/<hash>` | header data |
| `GET /api/getdifficulty` | current difficulty |
| `GET /api/getmininginfo` | network hashrate estimate |
| `GET /api/getmempoolinfo` | mempool stats |
| `GET /api/getrawtransaction/<txid>` | raw transaction |
| `GET /api/gettxoutsetinfo` | UTXO set / issued supply |

All values come from a real node. Until mainnet activation the API serves
**testnet** data and is labeled as such; testnet data is never presented as mainnet.

### Notes
- Only read-only methods are exposed publicly; no wallet, mining-control, or
  mutating calls.
- Responses are JSON. Errors return a non-200 status with a JSON error body.
- The API is rate-limited; integrators should cache and back off on 429.

---

## Türkçe

### Düğüm RPC
Orenvium, standart Bitcoin Core JSON-RPC arayüzünü `orenvium-cli` veya HTTP
(varsayılan bind `127.0.0.1`) üzerinden sunar. Yaygın metotlar yukarıdaki
İngilizce listede. Kimlik doğrulama `orenvium.conf`'taki `rpcuser`/`rpcpassword`
ile yapılır. **RPC'yi localhost'ta tutun; asla halka açmayın.**

### Herkese açık salt-okunur API
nginx arkasında, hız-sınırlı, salt-okunur (cüzdan/değiştirici metot yok) bir HTTP
API sunulur. Taban URL: `https://orenvium.com/api/`. Uç noktalar yukarıdaki
tabloda. Tüm değerler gerçek düğümden gelir. Mainnet aktivasyonuna kadar API
**testnet** verisi sunar ve bu şekilde etiketlenir; testnet verisi asla mainnet
gibi gösterilmez.

### Notlar
- Herkese yalnızca salt-okunur metotlar açıktır; cüzdan/madencilik-kontrol/
  değiştirici çağrı yoktur.
- Yanıtlar JSON'dur. Hatalar non-200 durum + JSON hata gövdesi döndürür.
- API hız-sınırlıdır; entegratörler önbellekleme yapmalı ve 429'da geri çekilmeli.
