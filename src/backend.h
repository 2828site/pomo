#pragma once

#include <QElapsedTimer>
#include <QObject>
#include <QProcess>
#include <QString>
#include <QTimer>

// The timer's whole state and its phase cycle. QML shows it and calls the
// invokables; nothing about the countdown lives in QML.
class Backend : public QObject {
    Q_OBJECT
    Q_PROPERTY(int phase READ phase NOTIFY phaseChanged)
    Q_PROPERTY(bool running READ running NOTIFY runningChanged)
    Q_PROPERTY(int remainingSeconds READ remainingSeconds NOTIFY timeChanged)
    Q_PROPERTY(qreal progress READ progress NOTIFY timeChanged)
    Q_PROPERTY(int completed READ completed NOTIFY completedChanged)
    Q_PROPERTY(int cycleLength READ cycleLength CONSTANT)
    // "" when notifications work, "missing" when notify-send isn't installed,
    // "failed" when it couldn't be run or exited with an error. QML turns the
    // code into a sentence so it follows a language switch.
    Q_PROPERTY(QString notificationProblem READ notificationProblem NOTIFY notificationProblemChanged)

public:
    // The order is mirrored by the phase constants in Main.qml.
    enum Phase { Focus, ShortBreak, LongBreak };
    Q_ENUM(Phase)

    struct Config {
        int focusSeconds = 25 * 60;
        int shortBreakSeconds = 5 * 60;
        int longBreakSeconds = 15 * 60;
        int cycleLength = 4;
        // Resolved on PATH; tests pass a fake script so they never notify.
        QString notifier = QStringLiteral("notify-send");
    };

    explicit Backend(QObject *parent = nullptr);
    explicit Backend(const Config &config, QObject *parent = nullptr);

    int phase() const { return m_phase; }
    bool running() const { return m_running; }
    int remainingSeconds() const;
    qreal progress() const;
    int completed() const { return m_completed; }
    int cycleLength() const { return m_config.cycleLength; }
    QString notificationProblem() const { return m_notificationProblem; }

    Q_INVOKABLE void primaryAction();
    Q_INVOKABLE void start();
    Q_INVOKABLE void pause();
    Q_INVOKABLE void skip();
    Q_INVOKABLE void reset();

signals:
    void phaseChanged();
    void runningChanged();
    void timeChanged();
    void completedChanged();
    void notificationProblemChanged();

private:
    qint64 currentRemainingMs() const;
    qint64 phaseTotalMs() const;
    void completePhase();
    void tick();
    void scheduleTick();
    void notify(const QString &title, const QString &body);
    void setNotificationProblem(const QString &problem);

    Config m_config;
    Phase m_phase = Focus;
    bool m_running = false;
    int m_completed = 0;
    qint64 m_remainingMs = 0;
    qint64 m_deadlineMs = 0;
    QElapsedTimer m_clock;
    QTimer m_tick;
    QString m_notifier;
    QString m_notificationProblem;
};
