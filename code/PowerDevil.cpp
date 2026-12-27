#include "PowerDevil.h"
#include <KGlobalAccel>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDebug>
#include <QKeySequence>

static void setKeys(const QString &action, const QList<QKeySequence> &keys)
{
    KGlobalAccel::self(); // registers the D-Bus types for QKeySequence
    QDBusMessage msg = QDBusMessage::createMethodCall(
        "org.kde.kglobalaccel", "/kglobalaccel", "org.kde.KGlobalAccel",
        "setForeignShortcutKeys");
    // KGlobalAccel action ids always have four parts
    const QStringList id{"org_kde_powerdevil", action, "Power Management", action};
    msg << id << QVariant::fromValue(keys);
    const QDBusMessage reply = QDBusConnection::sessionBus().call(msg);
    if (reply.type() == QDBusMessage::ErrorMessage)
        qWarning() << "Could not change shortcut:" << reply.errorMessage();
}

void PowerDevil::releaseBrightnessKeys()
{
    setKeys("Decrease Screen Brightness", {});
    setKeys("Increase Screen Brightness", {});
}

void PowerDevil::restoreBrightnessKeys()
{
    setKeys("Decrease Screen Brightness", {QKeySequence(Qt::Key_MonBrightnessDown)});
    setKeys("Increase Screen Brightness", {QKeySequence(Qt::Key_MonBrightnessUp)});
}
