#include "Controller.h"
#include <KGlobalAccel>
#include <QApplication>
#include <QDBusReply>
#include <QScreen>
#include <algorithm>

static void bind(QAction &a, const char *name, const QList<QKeySequence> &keys)
{
    a.setObjectName(name);
    a.setText(name);
    KGlobalAccel::self()->setDefaultShortcut(&a, keys);
    KGlobalAccel::self()->setShortcut(&a, keys, KGlobalAccel::NoAutoloading);
}

Controller::Controller()
    : m_config(Config::load()),
      m_brightness("org.kde.Solid.PowerManagement",
                   "/org/kde/Solid/PowerManagement/Actions/BrightnessControl",
                   "org.kde.Solid.PowerManagement.Actions.BrightnessControl",
                   QDBusConnection::sessionBus())
{
    createOverlays();
    connect(qApp, &QGuiApplication::screenAdded, this, [this] { createOverlays(); });
    connect(qApp, &QGuiApplication::screenRemoved, this, [this] { createOverlays(); });

    bind(m_down, "brightness-down", {QKeySequence(Qt::Key_MonBrightnessDown)});
    bind(m_up, "brightness-up", {QKeySequence(Qt::Key_MonBrightnessUp)});
    bind(m_toggle, "toggle", m_config.toggle);
    bind(m_increase, "increase", m_config.increase);
    bind(m_decrease, "decrease", m_config.decrease);

    connect(&m_down, &QAction::triggered, this, [this] { brightnessKey(-1); });
    connect(&m_up, &QAction::triggered, this, [this] { brightnessKey(1); });
    connect(&m_toggle, &QAction::triggered, this,
            [this] { setLevel(m_level ? 0 : m_config.preset, true); });
    connect(&m_increase, &QAction::triggered, this,
            [this] { setLevel(m_level + m_config.step, true); });
    connect(&m_decrease, &QAction::triggered, this,
            [this] { setLevel(m_level - m_config.step, true); });

    m_watcher.addPath(Config::path());
    connect(&m_watcher, &QFileSystemWatcher::fileChanged, this, [this] { reload(); });
    connect(&m_timer, &QTimer::timeout, this, [this] { poll(); });
    m_timer.start(250);

    if (m_config.enabledOnStart)
        setLevel(m_config.preset, false);
}

void Controller::createOverlays()
{
    m_overlays.clear();
    m_osd.reset();
    for (QScreen *screen : QGuiApplication::screens())
        m_overlays.push_back(std::make_unique<Overlay>(screen));
    if (QScreen *primary = QGuiApplication::primaryScreen())
        m_osd = std::make_unique<LevelIndicator>(primary);
    setLevel(m_level, false);
}

void Controller::setLevel(int alpha, bool notify)
{
    const bool wasOff = m_level == 0;
    m_level = alpha <= 0 ? 0 : std::clamp(alpha, m_config.minAlpha, m_config.maxAlpha);
    // remap the OSD so it stays above a newly shown overlay
    if (wasOff && m_level && m_osd)
        m_osd->hide();
    for (auto &overlay : m_overlays)
        overlay->setAlpha(m_level);
    if (notify && m_osd)
        m_osd->showLevel(LevelIndicator::ExtraDim,
                         m_level * 100 / std::max(1, m_config.maxAlpha));
}

int Controller::read(const char *method, int fallback)
{
    QDBusReply<int> reply = m_brightness.call(method);
    return reply.isValid() ? reply.value() : fallback;
}

void Controller::brightnessKey(int direction)
{
    // Up removes extra dim first, one step at a time
    if (direction > 0 && m_level > 0) {
        const int next = m_level - m_config.step;
        setLevel(next < m_config.minAlpha ? 0 : next, true);
        return;
    }
    const int current = read("brightness", -1);
    const int min = read("brightnessMin", -1);
    const int max = read("brightnessMax", -1);
    if (current < 0 || min < 0 || max <= min)
        return;
    if (direction < 0 && current <= min) {
        if (m_config.autoEnable)
            setLevel(m_level + m_config.step, true);
        return;
    }
    const int steps = std::clamp(read("brightnessSteps", 20), 1, 255);
    const int step = std::max(1, (max - min) / steps);
    const int next = std::clamp(current + direction * step, min, max);
    m_brightness.call("setBrightness", next);
    if (m_osd)
        m_osd->showLevel(LevelIndicator::Brightness, (next - min) * 100 / (max - min));
}

// Clears the dim if brightness is raised some other way (slider, AC plugged in)
void Controller::poll()
{
    const int current = read("brightness", -1);
    const int min = read("brightnessMin", -1);
    if (current < 0 || min < 0)
        return;
    const bool atMinimum = current <= min;
    if (m_wasAtMinimum && !atMinimum)
        setLevel(0, false);
    m_wasAtMinimum = atMinimum;
}

void Controller::reload()
{
    // editors often replace the file, which drops the watch
    if (!m_watcher.files().contains(Config::path()))
        m_watcher.addPath(Config::path());
    m_config = Config::load();
    bind(m_toggle, "toggle", m_config.toggle);
    bind(m_increase, "increase", m_config.increase);
    bind(m_decrease, "decrease", m_config.decrease);
    setLevel(m_level, false);
}
