// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#include <qt/minercontroller.h>

#include <qt/walletmodel.h>

#include <arith_uint256.h>
#include <consensus/amount.h>
#include <consensus/merkle.h>
#include <core_io.h>
#include <crypto/randomx_miner.h>
#include <interfaces/node.h>
#include <primitives/block.h>
#include <primitives/transaction.h>
#include <script/script.h>
#include <streams.h>
#include <uint256.h>
#include <univalue.h>
#include <util/strencodings.h>

#include <chrono>
#include <string>
#include <vector>

MinerController::MinerController(QObject* parent)
    : QObject(parent), m_miner(std::make_unique<OrvmFullMiner>()) {}

MinerController::~MinerController()
{
    stop();
    if (m_thread.joinable()) m_thread.join();
}

void MinerController::setModel(WalletModel* model)
{
    m_model = model;
    m_node = model ? &model->node() : nullptr;
}

void MinerController::start(int threads)
{
    if (m_running.load() || !m_node) return;
    if (m_thread.joinable()) m_thread.join();
    m_stop = false;
    m_running = true;
    m_hashes = 0;
    Q_EMIT runningChanged(true);
    m_thread = std::thread([this, threads] { run(threads); });
}

void MinerController::stop()
{
    m_stop = true;
}

static CScript ScriptFromHex(const std::string& hex)
{
    std::vector<unsigned char> b = ParseHex(hex);
    return CScript(b.begin(), b.end());
}

void MinerController::run(int threads)
{
    // Mine to a fresh wallet address for each new block (falls back to the last
    // good address if the wallet cannot supply a new one mid-session). Wallet RPCs
    // are directed at the selected wallet so multi-wallet setups pay the right one.
    const std::string walletName = m_model ? m_model->getWalletName().toStdString() : "";
    CScript minerScript;
    bool haveAddr = false;
    std::string lastSeedHex;

    uint32_t extranonce = 0;
    while (!m_stop.load()) {
        UniValue tmpl;
        try {
            UniValue params(UniValue::VARR), o(UniValue::VOBJ), rules(UniValue::VARR);
            rules.push_back("segwit");
            o.pushKV("rules", rules);
            params.push_back(o);
            tmpl = m_node->executeRpc("getblocktemplate", params, "");
        } catch (const std::exception& e) {
            Q_EMIT info(tr("getblocktemplate failed: %1").arg(e.what()));
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        } catch (...) {
            Q_EMIT info(tr("getblocktemplate failed (unknown error); retrying…"));
            std::this_thread::sleep_for(std::chrono::seconds(2));
            continue;
        }

        // Fresh mining address for this block (keep the last one on failure).
        try {
            UniValue noargs(UniValue::VARR);
            UniValue addr = m_node->executeRpc("getnewaddress", noargs, walletName);
            UniValue aiParams(UniValue::VARR);
            aiParams.push_back(addr.get_str());
            UniValue ai = m_node->executeRpc("getaddressinfo", aiParams, walletName);
            minerScript = ScriptFromHex(ai.find_value("scriptPubKey").get_str());
            haveAddr = true;
        } catch (const std::exception& e) {
            if (!haveAddr) { Q_EMIT info(tr("Could not obtain a mining address from the wallet: %1").arg(e.what())); break; }
        } catch (...) {
            if (!haveAddr) { Q_EMIT info(tr("Could not obtain a mining address from the wallet.")); break; }
        }

        const int height = tmpl.find_value("height").getInt<int>();
        const int version = tmpl.find_value("version").getInt<int>();
        const std::string prevHex = tmpl.find_value("previousblockhash").get_str();
        const uint32_t curtime = (uint32_t)tmpl.find_value("curtime").getInt<int64_t>();
        const uint32_t nBits = (uint32_t)std::stoul(tmpl.find_value("bits").get_str(), nullptr, 16);
        const CAmount cbValue = tmpl.find_value("coinbasevalue").getInt<int64_t>();
        const UniValue& wcv = tmpl.find_value("default_witness_commitment");
        const std::string wc = wcv.isStr() ? wcv.get_str() : "";
        const std::string rxseed = tmpl.find_value("rx_seedhash").get_str();

        CAmount founderValue = 0;
        std::string founderSpk;
        const UniValue& founder = tmpl.find_value("founder");
        if (founder.isObject()) {
            founderValue = founder.find_value("value").getInt<int64_t>();
            founderSpk = founder.find_value("scriptPubKey").get_str();
        }

        // Coinbase: BIP34 height (CScript encodes OP_1..OP_16 for small heights),
        // miner output, mandatory founder output, segwit witness commitment.
        CMutableTransaction cb;
        cb.version = 1;
        cb.vin.resize(1);
        cb.vin[0].prevout.SetNull();
        cb.vin[0].scriptSig = CScript() << height << CScriptNum(++extranonce);
        cb.vin[0].nSequence = 0xffffffff;
        cb.vin[0].scriptWitness.stack.assign(1, std::vector<unsigned char>(32, 0));
        cb.vout.emplace_back(cbValue, minerScript);
        if (founderValue > 0 && !founderSpk.empty())
            cb.vout.emplace_back(founderValue, ScriptFromHex(founderSpk));
        if (!wc.empty())
            cb.vout.emplace_back(CAmount{0}, ScriptFromHex(wc));

        CBlock block;
        block.nVersion = version;
        block.hashPrevBlock = uint256::FromHex(prevHex).value_or(uint256());
        block.nTime = curtime;
        block.nBits = nBits;
        block.nNonce = 0;
        block.vtx.push_back(MakeTransactionRef(std::move(cb)));
        const UniValue& txs = tmpl.find_value("transactions");
        for (size_t i = 0; i < txs.size(); ++i) {
            CMutableTransaction mtx;
            if (DecodeHexTx(mtx, txs[i].find_value("data").get_str()))
                block.vtx.push_back(MakeTransactionRef(std::move(mtx)));
        }
        block.hashMerkleRoot = BlockMerkleRoot(block);

        // RandomX seed (display hex -> internal bytes) and compact target -> big-endian.
        uint256 seed = uint256::FromHex(rxseed).value_or(uint256());
        unsigned char target_be[32];
        {
            arith_uint256 t;
            t.SetCompact(nBits);
            uint256 tu = ArithToUint256(t);
            for (int i = 0; i < 32; ++i) target_be[i] = tu.begin()[31 - i];
        }

        // Rebuild the RandomX dataset only when the epoch seed actually changes;
        // otherwise reuse it (no per-block rebuild, so hashrate does not drop to 0).
        if (rxseed != lastSeedHex) {
            Q_EMIT statusChanged(tr("Preparing RandomX dataset (uses ~2.3 GB RAM)…"));
            if (!m_miner->SetSeed(seed.begin(), 32, threads)) {
                Q_EMIT info(tr("Failed to build the RandomX dataset (not enough memory?)."));
                break;
            }
            lastSeedHex = rxseed;
        }

        DataStream ss;
        ss << static_cast<const CBlockHeader&>(block);
        const auto* hdr = reinterpret_cast<const unsigned char*>(ss.data());
        const size_t hdrLen = ss.size();

        Q_EMIT statusChanged(tr("Mining block %1…").arg(height));
        uint32_t foundNonce = 0;
        unsigned char outHash[32];
        const bool found = m_miner->Grind(hdr, hdrLen, 76, target_be, 0,
                                          threads, &m_stop, foundNonce, outHash, &m_hashes);
        if (!found) continue; // stopped / nonce space exhausted -> fresh template

        block.nNonce = foundNonce;
        DataStream bs;
        bs << TX_WITH_WITNESS(block);
        try {
            UniValue p(UniValue::VARR);
            p.push_back(HexStr(bs));
            UniValue res = m_node->executeRpc("submitblock", p, "");
            if (res.isNull()) {
                Q_EMIT blockFound(height, (double)cbValue / (double)COIN);
                Q_EMIT info(tr("Block %1 accepted (reward %2 ORVM).")
                                .arg(height).arg((double)cbValue / (double)COIN));
            } else {
                Q_EMIT info(tr("submitblock rejected: %1").arg(QString::fromStdString(res.get_str())));
            }
        } catch (const std::exception& e) {
            Q_EMIT info(tr("submitblock failed: %1").arg(e.what()));
        } catch (...) {
            Q_EMIT info(tr("submitblock failed (unknown error)."));
        }
    }

    m_running = false;
    Q_EMIT runningChanged(false);
    Q_EMIT statusChanged(tr("Stopped"));
}
