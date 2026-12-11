# Orenvium Mainnet Activation Procedure

Controlled runbook for switching Orenvium from testnet to public mainnet. Nothing
here is applied automatically — mainnet is launch-locked and every step below is a
deliberate action taken **only after the preconditions are met**.

## Preconditions (all must hold)
1. Independent third-party security audit complete; critical findings fixed.
   (`docs/AUDIT_PREP.md` is the scoping package, not the audit itself.)
2. Release signed: `SHA256SUMS.txt.asc` published with the maintainer key
   (`SIGNING.md`); signing key is separate from the founder wallet key.
3. DNS seeds resolve to reachable nodes (currently `seed.orenvium.com`,
   `testnet-seed.orenvium.com`, `testnet4-seed.orenvium.com` → `213.238.170.209`,
   DNS-only). Add more independent seed nodes so the network is not single-server.
4. Launch parameters unchanged: 23,000,000 cap · 2,000,000 founder @ block 1 ·
   20 ORVM reward · 120 s · 525,000 halving · genesis
   `261a0927665c01fcb40f6e8b34ec08f1c74a0e617cb7bb2d7ca8e07b64bc35ec` · founder
   script `0014f14d815447e7e010d4c3a75e483f58b905c1548c`.

## Unlock the build (deliberate, signed release only)
`src/kernel/chainparams.cpp` `CMainParams::m_launch_locked = true` → `false`, in a
reviewed commit, built and published as the signed v1.0.0 release. Do **not** ship
the ad-hoc unlocked test binary used for dry-runs. The node then starts on
`-chain=main` (guard: `src/init.cpp:905`).

## Server (VPS) — additive, reversible, respects customer services
1. `ufw allow 9833/tcp` (mainnet P2P). Keep RPC (9832) localhost-only; do not expose it.
2. `systemctl enable --now orenviumd-mainnet` (unit already staged, disabled,
   `/etc/systemd/system/orenviumd-mainnet.service`, user `orenvium`, datadir
   `/var/lib/orenvium-mainnet`, RPC localhost, limits). Clean genesis — do **not**
   import testnet or isolated dry-run blocks.
3. Verify block 1, when mined, pays exactly 2,000,000 ORVM to the founder script
   and 20 ORVM to the miner (consensus-enforced; see `feature_orenvium.py`).
4. Point the read-only API/explorer backend at the mainnet node (`-chain=main`,
   new RPC port) — same `orenvium-api.py` allowlist, localhost-bound.

## Website (controlled flip, then rebuild + redeploy `site-v2`)
The live stats and the phase badge already follow the API's chain automatically
(`assets/js/app.js`: badge = mainnet when `getblockchaininfo.chain === "main"`).
So switching the API backend (server step 4) flips the live height/difficulty/
supply/phase on its own. The remaining **static** edits, then `python build.py`
and redeploy:
- `build.py`: `RCTAG` → `v1.0.0`; `pages.py`: `DL_WIN`/`DL_LIN` → the stable
  filenames; remove the "release candidate / testnet" warning note on `/downloads`
  and the homepage "Honest status" testnet note.
- Downloads page → "v1.0.0 Stable".
- Keep testnet documented as a separate developer network.

## Invariants (never)
- No presale, ICO, countdown, forced membership, or guaranteed returns.
- No hidden admin or unlimited-mint path; anyone can run a node and CPU-mine.
- Do not migrate testnet/dry-run balances or blocks into mainnet.
- Do not present mainnet, real rewards, or a Stable release as live before it is.

## Rollback
Disable the service (`systemctl disable --now orenviumd-mainnet`), re-close ufw
9833, restore the previous site from the timestamped backup, and revert the
build flip. The launch-lock commit is the authoritative gate.
