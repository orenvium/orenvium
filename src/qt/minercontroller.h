// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#ifndef BITCOIN_QT_MINERCONTROLLER_H
#define BITCOIN_QT_MINERCONTROLLER_H

#include <atomic>
#include <cstdint>
#include <memory>
#include <thread>

#include <QObject>
#include <QString>

namespace interfaces { class Node; }
class WalletModel;
class OrvmFullMiner;

// Drives one-click RandomX full-dataset mining for the desktop wallet. It builds
// work from the local node's getblocktemplate (which already enforces the founder
// output and witness commitment), grinds with OrvmFullMiner, and submits winning
// blocks via submitblock. All node access goes through the in-process RPC, exactly
// as an external miner would, so there is no consensus logic duplicated here.
class MinerController : public QObject
{
    Q_OBJECT
public:
    explicit MinerController(QObject* parent = nullptr);
    ~MinerController();

    void setModel(WalletModel* model);
    bool isRunning() const { return m_running.load(); }
    // Total RandomX hashes computed since the last start() (for hashrate display).
    uint64_t hashesDone() const { return m_hashes.load(); }

public Q_SLOTS:
    void start(int threads);
    void stop();

Q_SIGNALS:
    void statusChanged(const QString& state);   // human-readable state line
    void info(const QString& msg);              // log/info line
    void blockFound(int height, double rewardOrvm);
    void runningChanged(bool running);

private:
    void run(int threads);

    WalletModel* m_model{nullptr};
    interfaces::Node* m_node{nullptr};
    std::unique_ptr<OrvmFullMiner> m_miner;
    std::thread m_thread;
    std::atomic<bool> m_stop{false};
    std::atomic<bool> m_running{false};
    std::atomic<uint64_t> m_hashes{0};
};

#endif // BITCOIN_QT_MINERCONTROLLER_H
