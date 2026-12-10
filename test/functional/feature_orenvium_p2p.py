#!/usr/bin/env python3
# Copyright (c) 2026 The Orenvium developers
# Distributed under the MIT software license.
"""Orenvium independent P2P network test.

Three independent nodes (separate datadirs/ports): block propagation, mining,
founder-rule validation from the wire, a cross-node transfer, and resync after
a restart. Proves the network runs with no central dependency.
"""
from test_framework.test_framework import BitcoinTestFramework
from test_framework.util import assert_equal

FOUNDER_SPK = "0014a84586364bc4e98078f8b5dfe69d922c6c7183d9"


class OrenviumP2PTest(BitcoinTestFramework):
    def add_options(self, parser):
        self.add_wallet_options(parser, legacy=False)  # descriptor (SQLite) wallets

    def set_test_params(self):
        self.setup_clean_chain = True
        self.num_nodes = 3

    def skip_test_if_missing_module(self):
        self.skip_if_no_wallet()

    def run_test(self):
        wallets = []
        for i, n in enumerate(self.nodes):
            n.createwallet(f"w{i}")
            wallets.append(n.get_wallet_rpc(f"w{i}"))
        addrs = [w.getnewaddress() for w in wallets]

        self.log.info("Mine 110 blocks on node0; propagate to all peers")
        self.generatetoaddress(self.nodes[0], 110, addrs[0])
        self.sync_all()
        assert_equal(len({n.getbestblockhash() for n in self.nodes}), 1)
        assert_equal(self.nodes[2].getblockcount(), 110)

        self.log.info("Every node validates the founder output of block 1 from the wire")
        for n in self.nodes:
            vout = n.getblock(n.getblockhash(1), 2)["tx"][0]["vout"]
            assert any(o["scriptPubKey"]["hex"] == FOUNDER_SPK for o in vout), n.index

        self.log.info("Cross-node transfer propagates, confirms, and credits the recipient")
        txid = wallets[0].sendtoaddress(addrs[1], 50)
        self.sync_mempools()
        assert txid in self.nodes[2].getrawmempool()
        self.generatetoaddress(self.nodes[0], 1, addrs[0])
        self.sync_all()
        assert_equal(wallets[1].getbalance(), 50)

        self.log.info("A restarted node re-synchronizes from its peers")
        self.restart_node(2)
        self.connect_nodes(2, 1)
        self.sync_blocks()
        assert_equal(self.nodes[2].getbestblockhash(), self.nodes[0].getbestblockhash())
        self.log.info("Independent P2P OK: propagation, mining, transfer, resync")


if __name__ == "__main__":
    OrenviumP2PTest(__file__).main()
