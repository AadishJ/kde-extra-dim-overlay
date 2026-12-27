#include "Osd.h"
#include <QDBusConnection>
#include <QDBusMessage>
#include <QVariant>

static void call(const char *method, const QVariantList &args)
{
    QDBusMessage msg = QDBusMessage::createMethodCall(
        "org.kde.plasmashell", "/org/kde/osdService", "org.kde.osdService", method);
    msg.setArguments(args);
    QDBusConnection::sessionBus().send(msg);
}

void Osd::brightness(int percent)
{
    call("brightnessChanged", {percent});
}

void Osd::extraDim(int percent)
{
    // Plasma's media volume popup accepts any label and icon.
    // It says "Muted" at 0, so show plain text there.
    if (percent <= 0)
        call("showText", {"brightness-low", "Extra dim off"});
    else
        call("mediaPlayerVolumeChanged", {percent, "Extra dim", "brightness-low"});
}
