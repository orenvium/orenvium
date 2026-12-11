// Copyright (c) 2026 The Orenvium developers
// Distributed under the MIT software license.
#include <qt/miningpage.h>

#include <qt/minercontroller.h>
#include <qt/walletmodel.h>

#include <QDateTime>
#include <QFont>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QThread>
#include <QTimer>
#include <QVBoxLayout>

MiningPage::MiningPage(const PlatformStyle* platformStyle, QWidget* parent)
    : QWidget(parent), m_controller(new MinerController(this)), m_timer(new QTimer(this))
{
    Q_UNUSED(platformStyle);
    const int cores = std::max(1, QThread::idealThreadCount());

    auto* title = new QLabel(tr("RandomX Mining"), this);
    QFont tf = title->font();
    tf.setPointSizeF(tf.pointSizeF() * 1.6);
    tf.setBold(true);
    title->setFont(tf);

    auto* desc = new QLabel(
        tr("Mine ORVM with your CPU. Mining builds a ~2.3 GB RandomX dataset in RAM, "
           "then pays block rewards to a fresh address in this wallet. This is pre-release "
           "software running on a test network — coins have no value."),
        this);
    desc->setWordWrap(true);

    m_threads = new QSpinBox(this);
    m_threads->setRange(1, cores);
    m_threads->setValue(std::max(1, cores / 2)); // conservative default: leave CPU headroom; user can raise
    m_threads->setSuffix(tr(" of %1 cores").arg(cores));

    m_startStop = new QPushButton(tr("Start mining"), this);
    m_startStop->setMinimumHeight(36);

    auto* controls = new QHBoxLayout();
    controls->addWidget(new QLabel(tr("Threads:"), this));
    controls->addWidget(m_threads);
    controls->addStretch();
    controls->addWidget(m_startStop);

    m_status = new QLabel(tr("Idle"), this);
    m_hashrate = new QLabel("0 H/s", this);
    m_cpu = new QLabel("0%", this);
    m_blocks = new QLabel("0", this);
    m_reward = new QLabel("0.00000000 ORVM", this);

    auto* stats = new QFormLayout();
    stats->addRow(tr("Status:"), m_status);
    stats->addRow(tr("Hashrate:"), m_hashrate);
    stats->addRow(tr("CPU usage:"), m_cpu);
    stats->addRow(tr("Blocks found:"), m_blocks);
    stats->addRow(tr("Mining rewards:"), m_reward);
    auto* statsBox = new QGroupBox(tr("Live statistics"), this);
    statsBox->setLayout(stats);

    m_log = new QPlainTextEdit(this);
    m_log->setReadOnly(true);
    m_log->setMaximumBlockCount(500);

    auto* root = new QVBoxLayout(this);
    root->addWidget(title);
    root->addWidget(desc);
    root->addLayout(controls);
    root->addWidget(statsBox);
    root->addWidget(new QLabel(tr("Activity log:"), this));
    root->addWidget(m_log, 1);

    connect(m_startStop, &QPushButton::clicked, this, &MiningPage::onStartStop);
    connect(m_controller, &MinerController::runningChanged, this, &MiningPage::onRunningChanged);
    connect(m_controller, &MinerController::statusChanged, this, &MiningPage::onStatus);
    connect(m_controller, &MinerController::info, this, &MiningPage::onInfo);
    connect(m_controller, &MinerController::blockFound, this, &MiningPage::onBlockFound);
    connect(m_timer, &QTimer::timeout, this, &MiningPage::onTick);
    m_timer->setInterval(1000);
}

MiningPage::~MiningPage() = default;

void MiningPage::setWalletModel(WalletModel* model)
{
    m_model = model;
    m_controller->setModel(model);
    if (m_startStop) m_startStop->setEnabled(model != nullptr);
}

void MiningPage::onStartStop()
{
    if (m_running) {
        m_status->setText(tr("Stopping…"));
        m_controller->stop();
        return;
    }
    if (!m_model) return;
    m_lastHashes = 0;
    m_lastMs = QDateTime::currentMSecsSinceEpoch();
    m_controller->start(m_threads->value());
    m_timer->start();
}

void MiningPage::onRunningChanged(bool running)
{
    m_running = running;
    m_threads->setEnabled(!running);
    m_startStop->setText(running ? tr("Stop mining") : tr("Start mining"));
    if (!running) {
        m_timer->stop();
        m_hashrate->setText("0 H/s");
        m_cpu->setText("0%");
    }
}

void MiningPage::onStatus(const QString& s) { m_status->setText(s); }

void MiningPage::onInfo(const QString& s) { appendLog(s); }

void MiningPage::onBlockFound(int height, double reward)
{
    ++m_blocksFound;
    m_totalReward += reward;
    m_blocks->setText(QString::number(m_blocksFound));
    m_reward->setText(QString::asprintf("%.8f ORVM", m_totalReward));
}

void MiningPage::onTick()
{
    const qint64 now = QDateTime::currentMSecsSinceEpoch();
    const uint64_t h = m_controller->hashesDone();
    const double dt = (now - m_lastMs) / 1000.0;
    if (dt > 0) {
        const double hps = double(h - m_lastHashes) / dt;
        m_hashrate->setText(hps >= 1000 ? QString::asprintf("%.2f kH/s", hps / 1000.0)
                                        : QString::asprintf("%.1f H/s", hps));
        // CPU usage is reported as the share of logical cores this miner is driving.
        const int cores = std::max(1, QThread::idealThreadCount());
        const int pct = int(100.0 * m_threads->value() / cores + 0.5);
        m_cpu->setText(QString("~%1% (%2/%3 threads)").arg(pct).arg(m_threads->value()).arg(cores));
    }
    m_lastHashes = h;
    m_lastMs = now;
}

void MiningPage::appendLog(const QString& line)
{
    m_log->appendPlainText(QDateTime::currentDateTime().toString("HH:mm:ss ") + line);
}
