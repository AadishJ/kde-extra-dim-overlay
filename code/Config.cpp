#include "Config.h"
#include <QDir>
#include <QFile>
#include <QSettings>
#include <QStandardPaths>
#include <algorithm>

QString Config::path()
{
    return QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
           + "/kde-extra-dim-overlay.conf";
}

void Config::createIfMissing()
{
    if (QFile::exists(path()))
        return;
    QDir().mkpath(QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation));
    if (QFile::copy(CONFIG_TEMPLATE, path()))
        QFile::setPermissions(path(), QFile::ReadOwner | QFile::WriteOwner);
}

static QList<QKeySequence> keys(const QSettings &s, const QString &name)
{
    // QSettings turns comma-separated values into a list, so join them back
    const QStringList parts = s.value("Shortcuts/" + name).toStringList();
    QList<QKeySequence> result;
    for (const QString &part : parts) {
        const QString text = part.trimmed();
        if (text.isEmpty() || text.compare("none", Qt::CaseInsensitive) == 0)
            continue;
        const auto seq = QKeySequence::fromString(text, QKeySequence::PortableText);
        if (!seq.isEmpty())
            result.append(seq);
    }
    return result;
}

Config Config::load()
{
    QSettings s(path(), QSettings::IniFormat);
    Config c;
    c.autoEnable = s.value("Overlay/auto_enable_at_minimum_brightness", true).toBool();
    c.enabledOnStart = s.value("Overlay/enabled_on_start", false).toBool();
    // capped below 255 so the screen can never turn fully black
    c.minAlpha = std::clamp(s.value("Overlay/minimum_alpha", 0).toInt(), 0, 230);
    c.maxAlpha = std::clamp(s.value("Overlay/maximum_alpha", 220).toInt(), c.minAlpha, 230);
    c.step = std::clamp(s.value("Overlay/step_alpha", 20).toInt(), 1, 255);
    c.preset = std::clamp(s.value("Overlay/dim_alpha", 120).toInt(), c.minAlpha, c.maxAlpha);
    c.toggle = keys(s, "toggle");
    c.increase = keys(s, "increase");
    c.decrease = keys(s, "decrease");
    return c;
}
