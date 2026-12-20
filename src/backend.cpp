#include "backend.h"

#include <QStandardPaths>
#include <limits>

Backend::Backend(QObject *parent) : Backend(Config{}, parent) {}

Backend::Backend(const Config &config, QObject *parent) : QObject(parent), m_config(config) {
    m_config.focusSeconds = qMax(1, m_config.focusSeconds);
    m_config.shortBreakSeconds = qMax(1, m_config.shortBreakSeconds);
    m_config.longBreakSeconds = qMax(1, m_config.longBreakSeconds);
    m_config.cycleLength = qMax(1, m_config.cycleLength);

    m_clock.start();
    m_remainingMs = phaseTotalMs();
    m_tick.setSingleShot(true);
    m_tick.setTimerType(Qt::PreciseTimer);
    connect(&m_tick, &QTimer::timeout, this, &Backend::tick);

    const QString requested = m_config.notifier.isEmpty() ? QStringLiteral("notify-send") : m_config.notifier;
    m_notifier = QStandardPaths::findExecutable(requested);
    if (m_notifier.isEmpty())
        m_notificationProblem = QStringLiteral("missing");
}

qint64 Backend::phaseTotalMs() const {
    switch (m_phase) {
    case Focus:
        return qint64(m_config.focusSeconds) * 1000;
    case ShortBreak:
        return qint64(m_config.shortBreakSeconds) * 1000;
    case LongBreak:
        return qint64(m_config.longBreakSeconds) * 1000;
    }
    return 0;
}

// While running, the clock is the source of truth, so a read between ticks
// (a pause, a property read) sees the time that has really passed.
qint64 Backend::currentRemainingMs() const {
    if (m_running)
        return qMax<qint64>(0, m_deadlineMs - m_clock.elapsed());
    return m_remainingMs;
}

int Backend::remainingSeconds() const {
    return int((currentRemainingMs() + 999) / 1000);
}

qreal Backend::progress() const {
    const qint64 total = phaseTotalMs();
    if (total <= 0)
        return 0;
    return qBound<qreal>(0, 1 - qreal(currentRemainingMs()) / qreal(total), 1);
}

void Backend::primaryAction() {
    if (m_running)
        pause();
    else
        start();
}

void Backend::start() {
    if (m_running)
        return;
    // A pause right at the deadline can leave no time on the clock.
    if (m_remainingMs <= 0) {
        completePhase();
        return;
    }
    m_running = true;
    m_deadlineMs = m_clock.elapsed() + m_remainingMs;
    emit runningChanged();
    scheduleTick();
}

void Backend::pause() {
    if (!m_running)
        return;
    m_tick.stop();
    m_remainingMs = qMax<qint64>(0, m_deadlineMs - m_clock.elapsed());
    m_running = false;
    emit runningChanged();
    emit timeChanged();
}

void Backend::skip() {
    const bool wasRunning = m_running;
    m_tick.stop();
    m_running = false;
    bool completedChangedFlag = false;
    if (m_phase == Focus) {
        // Skipping a focus session doesn't count as one done.
        m_phase = ShortBreak;
    } else {
        if (m_phase == LongBreak && m_completed != 0) {
            m_completed = 0;
            completedChangedFlag = true;
        }
        m_phase = Focus;
    }
    m_remainingMs = phaseTotalMs();
    if (wasRunning)
        emit runningChanged();
    emit phaseChanged();
    if (completedChangedFlag)
        emit completedChanged();
    emit timeChanged();
}

void Backend::reset() {
    const bool wasRunning = m_running;
    m_tick.stop();
    m_running = false;
    m_remainingMs = phaseTotalMs();
    if (wasRunning)
        emit runningChanged();
    emit timeChanged();
}

// The tick is scheduled for the moment the displayed second changes, so the
// clock stays accurate without waking up between seconds.
void Backend::scheduleTick() {
    m_tick.stop();
    if (!m_running)
        return;
    const qint64 remaining = m_deadlineMs - m_clock.elapsed();
    if (remaining <= 0) {
        m_remainingMs = 0;
        completePhase();
        return;
    }
    qint64 wait = remaining % 1000;
    if (wait == 0)
        wait = 1000;
    const qint64 capped = qMax<qint64>(1, qMin(wait, remaining));
    m_tick.start(int(qMin(capped, qint64(std::numeric_limits<int>::max()))));
}

void Backend::tick() {
    if (!m_running)
        return;
    const qint64 remaining = m_deadlineMs - m_clock.elapsed();
    if (remaining <= 0) {
        m_remainingMs = 0;
        completePhase();
        return;
    }
    m_remainingMs = remaining;
    emit timeChanged();
    scheduleTick();
}

void Backend::completePhase() {
    const Phase finished = m_phase;
    m_tick.stop();
    m_running = false;

    bool completedChangedFlag = false;
    Phase next = Focus;
    if (finished == Focus) {
        ++m_completed;
        completedChangedFlag = true;
        next = m_completed >= m_config.cycleLength ? LongBreak : ShortBreak;
    } else {
        if (finished == LongBreak && m_completed != 0) {
            m_completed = 0;
            completedChangedFlag = true;
        }
        next = Focus;
    }
    m_phase = next;
    m_remainingMs = phaseTotalMs();

    emit runningChanged();
    emit phaseChanged();
    if (completedChangedFlag)
        emit completedChanged();
    emit timeChanged();

    if (finished == Focus) {
        if (next == LongBreak)
            notify(tr("Focus session complete"), tr("Time for a long break."));
        else
            notify(tr("Focus session complete"), tr("Time for a short break."));
    } else {
        notify(tr("Break complete"), tr("Time to focus."));
    }
}

void Backend::notify(const QString &title, const QString &body) {
    if (m_notifier.isEmpty())
        return;
    auto *process = new QProcess(this);
    connect(process, &QProcess::errorOccurred, this, [this, process](QProcess::ProcessError error) {
        if (error == QProcess::FailedToStart) {
            setNotificationProblem(QStringLiteral("failed"));
            process->deleteLater();
        }
    });
    connect(process, &QProcess::finished, this, [this, process](int exitCode, QProcess::ExitStatus status) {
        if (exitCode == 0 && status == QProcess::NormalExit)
            setNotificationProblem({});
        else
            setNotificationProblem(QStringLiteral("failed"));
        process->deleteLater();
    });
    process->start(m_notifier, {"-a", "Pomo", "-i", "pomo", title, body});
}

void Backend::setNotificationProblem(const QString &problem) {
    if (m_notificationProblem == problem)
        return;
    m_notificationProblem = problem;
    emit notificationProblemChanged();
}
