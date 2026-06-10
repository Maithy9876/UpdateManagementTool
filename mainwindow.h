#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QDateTime>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onUpdateClicked();
    void onDbTimerTick();
    void onMimicTimerTick();

private:
    Ui::MainWindow *ui;

    // Timers for simulated progress (placeholders for future UpdateWorker threads)
    QTimer *m_dbTimer;
    QTimer *m_mimicTimer;

    int m_dbProgress;
    int m_mimicProgress;

    void applyStyleSheet();
    void setupInitialState();
    void logMessage(const QString &message, const QString &colorHex = "#4FC3F7");
    void logDiagnostic(const QString &component, const QString &status);
    void setControlsEnabled(bool enabled);
    void resetProgress();
    void finalizeUpdate();

    QString currentTimestamp() const;
};

#endif // MAINWINDOW_H