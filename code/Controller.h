#pragma once
#include "Config.h"
#include "LevelIndicator.h"
#include "Overlay.h"
#include <QAction>
#include <QDBusInterface>
#include <QFileSystemWatcher>
#include <memory>
#include <vector>

class Controller : public QObject {
public:
    Controller();
private:
    void createOverlays();
    void setLevel(int alpha, bool notify);
    void brightnessKey(int direction);
    void poll();
    void reload();
    int read(const char *method, int fallback);

    Config m_config;
    int m_level = 0;
    bool m_wasAtMinimum = false;
    std::vector<std::unique_ptr<Overlay>> m_overlays;
    std::unique_ptr<LevelIndicator> m_osd;
    QDBusInterface m_brightness;
    QAction m_toggle, m_increase, m_decrease, m_down, m_up;
    QFileSystemWatcher m_watcher;
    QTimer m_timer;
};
