#pragma once
#include <QKeySequence>
#include <QList>
#include <QString>

struct Config {
    bool autoEnable = true;
    bool enabledOnStart = false;
    int minAlpha = 0, maxAlpha = 220, step = 20, preset = 120;
    QList<QKeySequence> toggle, increase, decrease;

    static QString path();
    static void createIfMissing();
    static Config load();
};
