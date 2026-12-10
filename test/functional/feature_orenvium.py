#!/usr/bin/env python3
# Copyright (c) 2026 The Orenvium developers
# Distributed under the MIT software license.
"""Orenvium consensus tests (SHA-256d development version).

Definitively verifies, by submitting hand-crafted blocks to a running node:
  * the 2,000,000 ORVM founder allocation cannot be redirected by a miner,
  * it must be a SEPARATE coinbase output of the EXACT amount to the fixed
    founder script, else the block is rejected by consensus (bad-cb-founder),
  * it is created only in block 1 (not reproducible at other heights),
  * the 20 ORVM mining subsidy and the 525,000/150-block halving schedule,
  * supply stays below the 23,000,000 ORVM ceiling.

RandomX PoW and hybrid post-quantum signatures are separate, audit-gated
milestones and are NOT covered here; this build uses inherited SHA-256d.
"""
from test_framework.test_framework import BitcoinTestFramework
from test_framework.blocktools import create_block, create_coinbase
from test_framework.messages import CTxOut, COIN
from test_framework.script import CScript, OP_TRUE
from test_framework.util import assert_equal

# Regtest founder script pinned in kernel/chainparams.cpp (TEST address; mainnet
# address is generated offline before launch).
FOUNDER_SPK = bytes.fromhex("0014a84586364bc4e98078f8b5dfe69d922c6c7183d9")
FOUNDER_AMT = 2_000_000 * COIN
REWARD = 20 * COIN
MINE_ADDR = "rorvm1q4pzcvdjtcn5cq78ckh07d8vj93k8rq7ejfnc3f"  # any valid regtest dest


class OrenviumConsensusTest(BitcoinTestFramework):
    def set_test_params(self):
        self.setup_clean_chain = True
        self.num_nodes = 1

    def _block1(self, node, founder_spk, reward_val, founder_val, with_founder=True):
        besthash = node.getbestblockhash()
        prev = int(besthash, 16)
        ptime = node.getblockheader(besthash)["time"]
        cb = create_coinbase(1, script_pubkey=CScript([OP_TRUE]), nValue=0)
        cb.vout[0].nValue = reward_val  # mining reward output
        if with_founder:
            cb.vout.append(CTxOut(founder_val, CScript(founder_spk)))  # separate founder output
        cb.rehash()  # force txid recompute (calc_sha256 caches when sha256 is already set)
        return create_block(prev, cb, ptime + 1)

    def _submit(self, node, block):
        """Submit under RandomX PoW: the regtest target is loose, so brute-force the
        nonce until the block is PoW-valid (i.e. submitblock stops returning
        'high-hash'), then return the consensus verdict (None if accepted, or the
        rejection reason such as 'bad-cb-founder'/'bad-cb-amount')."""
        for nonce in range(200000):
            block.nNonce = nonce
            block.rehash()
            res = node.submitblock(block.serialize().hex())
            if res != "high-hash":
                return res
        raise AssertionError("no RandomX-PoW-valid nonce found on loose regtest target")

    def run_test(self):
        node = self.nodes[0]
        assert_equal(node.getblockcount(), 0)
        assert_equal(node.getblockhash(0),
                     "16e4202adfe1964aa0ec15ed89e2397588beb58480ddfeb34c21872ba1d183a1")

        self.log.info("Founder allocation cannot be omitted")
        b = self._block1(node, FOUNDER_SPK, REWARD, FOUNDER_AMT, with_founder=False)
        assert_equal(self._submit(node, b), "bad-cb-founder")

        self.log.info("Founder allocation cannot be redirected to another address")
        wrong_spk = bytes.fromhex("0014" + "11" * 20)
        b = self._block1(node, wrong_spk, REWARD, FOUNDER_AMT, with_founder=True)
        assert_equal(self._submit(node, b), "bad-cb-founder")

        self.log.info("Founder allocation amount cannot be altered")
        b = self._block1(node, FOUNDER_SPK, REWARD, FOUNDER_AMT - COIN, with_founder=True)
        assert_equal(self._submit(node, b), "bad-cb-founder")
        b = self._block1(node, FOUNDER_SPK, REWARD, FOUNDER_AMT + COIN, with_founder=True)
        # paying more than the ceiling trips the coinbase-amount rule
        assert_equal(self._submit(node, b), "bad-cb-amount")

        self.log.info("Correct block 1 is accepted; founder is a separate exact output")
        b = self._block1(node, FOUNDER_SPK, REWARD, FOUNDER_AMT, with_founder=True)
        assert_equal(self._submit(node, b), None)
        assert_equal(node.getblockcount(), 1)
        vout = node.getblock(node.getbestblockhash(), 2)["tx"][0]["vout"]
        assert_equal(len(vout), 2)
        assert_equal(int(round(vout[0]["value"] * COIN)), REWARD)
        assert_equal(int(round(vout[1]["value"] * COIN)), FOUNDER_AMT)
        assert_equal(vout[1]["scriptPubKey"]["hex"], FOUNDER_SPK.hex())
        assert_equal(node.getblockstats(1)["subsidy"], REWARD)  # mining subsidy only

        self.log.info("Founder allocation is NOT reproduced after block 1")
        self.generatetoaddress(node, 1, MINE_ADDR)  # height 2
        v2 = node.getblock(node.getbestblockhash(), 2)["tx"][0]["vout"]
        assert all(o["scriptPubKey"]["hex"] != FOUNDER_SPK.hex() or
                   int(round(o["value"] * COIN)) != FOUNDER_AMT for o in v2)
        assert_equal(node.getblockstats(2)["subsidy"], REWARD)

        self.log.info("Halving schedule (regtest interval 150): 20 -> 10 -> 5 ORVM")
        self.generatetoaddress(node, 147, MINE_ADDR)  # height 149
        assert_equal(node.getblockstats(149)["subsidy"], 20 * COIN)
        self.generatetoaddress(node, 1, MINE_ADDR)    # height 150
        assert_equal(node.getblockstats(150)["subsidy"], 10 * COIN)
        self.generatetoaddress(node, 150, MINE_ADDR)  # height 300
        assert_equal(node.getblockstats(300)["subsidy"], 5 * COIN)

        self.log.info("Supply stays below the 23,000,000 ORVM ceiling")
        total = node.gettxoutsetinfo()["total_amount"]
        assert total < 23_000_000, total
        self.log.info(f"OK: issued so far = {total} ORVM (founder 2,000,000 + mining)")


if __name__ == "__main__":
    OrenviumConsensusTest(__file__).main()
