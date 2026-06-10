#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QDateTime>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_dbTimer(new QTimer(this))
    , m_mimicTimer(new QTimer(this))
    , m_dbProgress(0)
    , m_mimicProgress(0)
{
    ui->setupUi(this);

    applyStyleSheet();
    setupInitialState();

    connect(ui->btnUpdate, &QPushButton::clicked, this, &MainWindow::onUpdateClicked);
    connect(m_dbTimer,    &QTimer::timeout,       this, &MainWindow::onDbTimerTick);
    connect(m_mimicTimer, &QTimer::timeout,       this, &MainWindow::onMimicTimerTick);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ─── Setup ───────────────────────────────────────────────────────────────────

void MainWindow::setupInitialState()
{
    ui->statusBar->showMessage("  Ready  |  No update in progress");
    resetProgress();

    // Welcome message in diagnostics
    logMessage("=== Update Management Tool v1.0 ===", "#4FC3F7");
    logMessage("System ready. Select a target system and click UPDATE.", "#90A4AE");
}

void MainWindow::resetProgress()
{
    m_dbProgress    = 0;
    m_mimicProgress = 0;
    ui->progressDatabase->setValue(0);
    ui->progressMimic->setValue(0);
    ui->lblDbPercent->setText("0%");
    ui->lblMimicPercent->setText("0%");
}

// ─── Stylesheet ──────────────────────────────────────────────────────────────

void MainWindow::applyStyleSheet()
{
    const QString style = R"(

/* ── Global ── */
QMainWindow, QWidget#centralwidget, QWidget#bodyWidget {
    background-color: #ECF0F5;
    font-family: "Segoe UI", Arial, sans-serif;
    font-size: 13px;
    color: #1A2B3C;
}

/* ── Title Bar ── */
QWidget#titleBar {
    background-color: #1A3A5C;
    border-bottom: 2px solid #0F2840;
}

QLabel#lblTitle {
    color: #FFFFFF;
    font-size: 20px;
    font-weight: bold;
    letter-spacing: 1px;
}

QLabel#lblVersion {
    color: #90CAF9;
    font-size: 11px;
    letter-spacing: 2px;
}

/* ── Group Boxes ── */
QGroupBox {
    background-color: #FFFFFF;
    border: 1px solid #CBD5E1;
    border-radius: 4px;
    margin-top: 10px;
    padding-top: 6px;
    font-weight: bold;
    font-size: 12px;
    color: #1A3A5C;
}

QGroupBox::title {
    subcontrol-origin: margin;
    subcontrol-position: top left;
    padding: 0 8px;
    left: 10px;
    color: #1A3A5C;
}

/* ── Labels ── */
QLabel#lblSystem,
QLabel#lblDbProgress,
QLabel#lblMimicProgress {
    font-weight: 600;
    color: #2C4A6E;
}

QLabel#lblDbPercent,
QLabel#lblMimicPercent {
    font-weight: bold;
    color: #1A3A5C;
    min-width: 40px;
}

/* ── ComboBox ── */
QComboBox#cmbSystem {
    background-color: #FFFFFF;
    border: 1px solid #90A4AE;
    border-radius: 3px;
    padding: 5px 10px;
    min-width: 200px;
    color: #1A2B3C;
    font-size: 13px;
}

QComboBox#cmbSystem:focus {
    border: 1px solid #185FA5;
}

QComboBox#cmbSystem::drop-down {
    border: none;
    width: 20px;
}

QComboBox QAbstractItemView {
    background-color: #FFFFFF;
    border: 1px solid #90A4AE;
    selection-background-color: #D0E8FF;
    selection-color: #1A2B3C;
}

/* ── Checkboxes ── */
QCheckBox#chkDatabase,
QCheckBox#chkMimic {
    font-size: 13px;
    color: #1A2B3C;
    spacing: 8px;
}

QCheckBox#chkDatabase::indicator,
QCheckBox#chkMimic::indicator {
    width: 16px;
    height: 16px;
    border: 1px solid #90A4AE;
    border-radius: 2px;
    background-color: #FFFFFF;
}

QCheckBox#chkDatabase::indicator:checked {
    background-color: #185FA5;
    border-color: #185FA5;
    image: none;
}

QCheckBox#chkMimic::indicator:checked {
    background-color: #0F6E56;
    border-color: #0F6E56;
    image: none;
}

/* ── Progress Bars ── */
QProgressBar#progressDatabase {
    border: 1px solid #B0BEC5;
    border-radius: 3px;
    background-color: #E3EAF2;
    height: 18px;
    text-align: center;
}

QProgressBar#progressDatabase::chunk {
    background-color: #185FA5;
    border-radius: 2px;
}

QProgressBar#progressMimic {
    border: 1px solid #B0BEC5;
    border-radius: 3px;
    background-color: #E3F0EC;
    height: 18px;
    text-align: center;
}

QProgressBar#progressMimic::chunk {
    background-color: #0F6E56;
    border-radius: 2px;
}

/* ── UPDATE Button ── */
QPushButton#btnUpdate {
    background-color: #185FA5;
    color: #FFFFFF;
    border: none;
    border-radius: 4px;
    font-size: 15px;
    font-weight: bold;
    letter-spacing: 3px;
    padding: 10px 40px;
}

QPushButton#btnUpdate:hover {
    background-color: #1E75C8;
    border: 1px solid #5AABFF;
}

QPushButton#btnUpdate:pressed {
    background-color: #0F4A82;
}

QPushButton#btnUpdate:disabled {
    background-color: #6B8CAD;
    color: #C0D4E8;
}

/* ── Diagnostics Text Browser ── */
QTextBrowser#txtDiagnostics {
    background-color: #0D1B2A;
    color: #CFD8DC;
    border: 1px solid #2A4A6C;
    border-radius: 3px;
    font-family: "Consolas", "Courier New", monospace;
    font-size: 12px;
    padding: 6px;
}

/* ── Status Bar ── */
QStatusBar {
    background-color: #D0E8FF;
    color: #1A3A5C;
    font-size: 11px;
    font-weight: 600;
    border-top: 1px solid #90B8D8;
}

    )";

    this->setStyleSheet(style);
}

// ─── Slots ───────────────────────────────────────────────────────────────────

void MainWindow::onUpdateClicked()
{
    // Validate system selection
    if (ui->cmbSystem->currentIndex() == 0) {
        QMessageBox::warning(this,
                             "No System Selected",
                             "Please select a target system before proceeding.");
        return;
    }

    bool doDb    = ui->chkDatabase->isChecked();
    bool doMimic = ui->chkMimic->isChecked();

    if (!doDb && !doMimic) {
        QMessageBox::warning(this,
                             "Nothing Selected",
                             "Please select at least one update type (Database or Mimic).");
        return;
    }

    setControlsEnabled(false);
    resetProgress();

    ui->statusBar->showMessage("  Updating  |  " + ui->cmbSystem->currentText());

    logMessage("─────────────────────────────────────────", "#2A4A6C");
    logMessage("UPDATE INITIATED → " + ui->cmbSystem->currentText(), "#4FC3F7");
    logMessage("─────────────────────────────────────────", "#2A4A6C");

    if (doDb) {
        logMessage("Database Update Started", "#4FC3F7");
        m_dbTimer->start(40); // 40ms × 100 steps ≈ 4 seconds
    } else {
        ui->progressDatabase->setValue(100);
        ui->lblDbPercent->setText("100%");
        logMessage("Database Update SKIPPED", "#90A4AE");
    }

    if (!doDb && doMimic) {
        // Only mimic: start immediately
        logMessage("Mimic Update Started", "#81C784");
        m_mimicTimer->start(50);
    }
    // If doDb is true, mimic starts after DB completes (see onDbTimerTick)
}

void MainWindow::onDbTimerTick()
{
    m_dbProgress++;
    ui->progressDatabase->setValue(m_dbProgress);
    ui->lblDbPercent->setText(QString::number(m_dbProgress) + "%");

    if (m_dbProgress >= 100) {
        m_dbTimer->stop();
        logMessage("Database Update Completed ✓", "#4FC3F7");

        if (ui->chkMimic->isChecked()) {
            logMessage("Mimic Update Started", "#81C784");
            m_mimicTimer->start(50);
        } else {
            finalizeUpdate();
        }
    }
}

void MainWindow::onMimicTimerTick()
{
    m_mimicProgress++;
    ui->progressMimic->setValue(m_mimicProgress);
    ui->lblMimicPercent->setText(QString::number(m_mimicProgress) + "%");

    if (m_mimicProgress >= 100) {
        m_mimicTimer->stop();
        logMessage("Mimic Update Completed ✓", "#81C784");
        finalizeUpdate();
    }
}

// ─── Helpers ─────────────────────────────────────────────────────────────────

void MainWindow::finalizeUpdate()
{
    logMessage("─────────────────────────────────────────", "#2A4A6C");
    logMessage("SYSTEM DIAGNOSTICS", "#FFD54F");
    logMessage("─────────────────────────────────────────", "#2A4A6C");

    logDiagnostic("LAN1",  "HEALTHY");
    logDiagnostic("LAN2",  "HEALTHY");
    logDiagnostic("DISK",  "HEALTHY");
    logDiagnostic("PROC1", "FAULTY");

    logMessage("─────────────────────────────────────────", "#2A4A6C");
    logMessage("UPDATE SEQUENCE COMPLETE", "#4FC3F7");

    ui->statusBar->showMessage("  Complete  |  Last updated: " + currentTimestamp());

    setControlsEnabled(true);
}

void MainWindow::logMessage(const QString &message, const QString &colorHex)
{
    const QString timestamp = currentTimestamp();
    const QString html = QString(
                             "<span style='color:#546E7A;'>%1</span> "
                             "<span style='color:%2;'>%3</span>"
                             ).arg(timestamp, colorHex, message.toHtmlEscaped());

    ui->txtDiagnostics->append(html);
}

void MainWindow::logDiagnostic(const QString &component, const QString &status)
{
    QString color;
    QString dot;

    if (status == "HEALTHY") {
        color = "#66BB6A";  // green
        dot   = "●";
    } else if (status == "FAULTY") {
        color = "#EF5350";  // red
        dot   = "●";
    } else {
        color = "#FFA726";  // orange (WARNING)
        dot   = "●";
    }

    const QString html = QString(
                             "<span style='color:#546E7A;'>%1</span> "
                             "<span style='color:#90A4AE;font-family:Consolas;'>%-6s</span>"
                             "<span style='color:%2;'> %3 </span>"
                             "<span style='color:%2;font-weight:bold;'>%4</span>"
                             ).arg(currentTimestamp(), color, dot, status);

    // Use a cleaner format
    const QString htmlClean = QString(
                                  "<span style='color:#546E7A;'>%1</span>  "
                                  "<span style='color:#90CAF9;font-family:Consolas;min-width:60px;display:inline-block;'>%2</span>"
                                  "  <span style='color:%3;'>%4</span>"
                                  "  <span style='color:%3;font-weight:bold;'>%5</span>"
                                  ).arg(currentTimestamp(), component, color, dot, status);

    ui->txtDiagnostics->append(htmlClean);
}

void MainWindow::setControlsEnabled(bool enabled)
{
    ui->cmbSystem->setEnabled(enabled);
    ui->chkDatabase->setEnabled(enabled);
    ui->chkMimic->setEnabled(enabled);
    ui->btnUpdate->setEnabled(enabled);
}

QString MainWindow::currentTimestamp() const
{
    return QDateTime::currentDateTime().toString("HH:mm:ss");
}