#!/usr/bin/env python3
# Copyright (c) 2026 The Orenvium developers
# Distributed under the MIT software license.
"""Orenvium RandomX proof-of-work consensus test (regtest, fRandomXPoW=true).

Verifies, on a clean chain:
  1. RPC mining (generatetoaddress) produces blocks that pass RandomX validation.
  2. Block 1 carries the separate 2,000,000 ORVM founder output under RandomX.
  3. NO SHA-256d FALLBACK: a block that is valid under SHA-256d PoW (its SHA-256d
     header hash is <= the nBits target) and otherwise fully valid is still
     REJECTED with 'high-hash' because its RandomX hash does not meet the target.
     On regtest the target is very loose, so a SHA-256d-valid header passes RandomX
     ~50% of the time; we scan nonces until one is SHA-256d-valid but RandomX-invalid.
"""
from decimal import Decimal

from test_framework.test_framework import BitcoinTestFramework
from test_framework.blocktools import create_block, create_coinbase
from test_framework.messages import COIN
from test_framework.script import CScript, OP_TRUE
from test_framework.util import assert_equal

FOUNDER_SPK = "0014a84586364bc4e98078f8b5dfe69d922c6c7183d9"


def target_from_nbits(nbits):
    exp = nbits >> 24
    mant = nbits & 0x007fffff
    return mant << (8 * (exp - 3)) if exp > 3 else mant >> (8 * (3 - exp))


class OrenviumRandomXTest(BitcoinTestFramework):
    def add_options(self, parser):
        self.add_wallet_options(parser, legacy=False)

    def set_test_params(self):
        self.num_nodes = 1
        self.setup_clean_chain = True

    def _valid_block_on_tip(self, node):
        """A structurally valid height-N block on the current tip (correct 20 ORVM
        coinbase, no founder output since N>1). PoW nonce left for the caller."""
        best = node.getbestblockhash()
        prev = int(best, 16)
        height = node.getblockcount() + 1
        ptime = node.getblock(best)["time"] + 1
        cb = create_coinbase(height, script_pubkey=CScript([OP_TRUE]), nValue=0)
        cb.vout[0].nValue = 20 * COIN  # exact subsidy; avoids bad-cb-amount masking
        cb.rehash()
        return create_block(prev, cb, ptime)

    def run_test(self):
        node = self.nodes[0]
        self.init_wallet(node=0)
        addr = node.getnewaddress()

        # 1) RandomX mining via RPC is accepted.
        self.generatetoaddress(node, 1, addr)
        assert_equal(node.getblockcount(), 1)

        # 2) Block 1 has the separate founder output (2,000,000 ORVM to founderScript).
        b1 = node.getblock(node.getblockhash(1), 2)
        vouts = b1["tx"][0]["vout"]
        founder = [o for o in vouts if o["scriptPubKey"]["hex"] == FOUNDER_SPK]
        assert_equal(len(founder), 1)
        assert_equal(founder[0]["value"], Decimal("2000000"))
        assert any(o["value"] == Decimal("20") for o in vouts), "no separate 20 ORVM reward output"
        self.log.info("Block 1 founder output verified under RandomX (2,000,000 + 20 separate)")

        # 3) No SHA-256d fallback: find a header that IS SHA-256d-valid but RandomX
        #    rejects it. Each accepted block (RandomX also satisfied) advances the
        #    tip; we keep scanning until we hit a SHA-256d-valid/RandomX-invalid one.
        saw_rejected = False
        submits = 0
        nonce = 0
        while submits < 60 and nonce < 100000:
            blk = self._valid_block_on_tip(node)
            target = target_from_nbits(blk.nBits)
            blk.nNonce = nonce
            nonce += 1
            blk.rehash()
            if blk.sha256 > target:
                continue  # not SHA-256d-valid; not interesting
            submits += 1
            res = node.submitblock(blk.serialize().hex())
            if res == "high-hash":
                saw_rejected = True
                self.log.info("SHA-256d-valid block REJECTED by RandomX ('high-hash') at nonce %d "
                              "-> no SHA-256d fallback" % (nonce - 1))
                break
            # res is None => RandomX also accepted it (loose regtest target); tip moved on.
        assert saw_rejected, "could not find a SHA-256d-valid/RandomX-invalid block in %d submits" % submits

        # 4) RandomX mining continues to extend the chain after the rejection.
        h = node.getblockcount()
        self.generatetoaddress(node, 2, addr)
        assert_equal(node.getblockcount(), h + 2)
        self.log.info("RandomX chain extended; RandomX is the sole PoW authority")


if __name__ == '__main__':
    OrenviumRandomXTest(__file__).main()
