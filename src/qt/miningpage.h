// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#ifndef BITCOIN_QT_MININGPAGE_H
#define BITCOIN_QT_MININGPAGE_H

#include <cstdint>

#include <QWidget>

class MinerController;
class PlatformStyle;
class WalletModel;

QT_BEGIN_NAMESPACE
class QLabel;
class QPushButton;
class QSpinBox;
class QPlainTextEdit;
class QTimer;
QT_END_NAMESPACE

// One-click RandomX mining tab for Orenvium Core: pick thread count, press Start,
// and the local node mines to a fresh wallet address. Shows live hashrate, CPU
// usage, blocks found and accumulated reward. No terminal required.
class MiningPage : public QWidget
{
    Q_OBJECT
public:
    explicit MiningPage(const PlatformStyle* platformStyle, QWidget* parent = nullptr);
    ~MiningPage();

    void setWalletModel(WalletModel* model);

private Q_SLOTS:
    void onStartStop();
    void onRunningChanged(bool running);
    void onStatus(const QString& s);
    void onInfo(const QString& s);
    void onBlockFound(int height, double reward);
    void onTick();

private:
    void appendLog(const QString& line);

    WalletModel* m_model{nullptr};
    MinerController* m_controller{nullptr};
    QTimer* m_timer{nullptr};

    QSpinBox* m_threads{nullptr};
    QPushButton* m_startStop{nullptr};
    QLabel* m_status{nullptr};
    QLabel* m_hashrate{nullptr};
    QLabel* m_cpu{nullptr};
    QLabel* m_blocks{nullptr};
    QLabel* m_reward{nullptr};
    QPlainTextEdit* m_log{nullptr};

    bool m_running{false};
    uint64_t m_lastHashes{0};
    qint64 m_lastMs{0};
    int m_blocksFound{0};
    double m_totalReward{0.0};
};

#endif // BITCOIN_QT_MININGPAGE_H
