#include "LevelIndicator.h"
#include <LayerShellQt/window.h>
#include <QPainter>
#include <QPainterPath>
#include <QScreen>
#include <QWindow>
#include <algorithm>

LevelIndicator::LevelIndicator(QScreen *screen)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowTransparentForInput);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setFixedSize(340, 104);
    createWinId();
    windowHandle()->setScreen(screen);

    auto *layer = LayerShellQt::Window::get(windowHandle());
    layer->setAnchors(LayerShellQt::Window::Anchors(LayerShellQt::Window::AnchorTop));
    layer->setMargins(QMargins(0, 48, 0, 0));
    layer->setLayer(LayerShellQt::Window::LayerOverlay);
    layer->setExclusiveZone(-1);
    layer->setKeyboardInteractivity(LayerShellQt::Window::KeyboardInteractivityNone);
    layer->setScope("kde-extra-dim-overlay-level");

    m_hide.setSingleShot(true);
    connect(&m_hide, &QTimer::timeout, this, &QWidget::hide);
}

void LevelIndicator::showLevel(Mode mode, int percent)
{
    m_mode = mode;
    m_percent = std::clamp(percent, 0, 100);
    show();
    update();
    m_hide.start(1600);
}

void LevelIndicator::paintEvent(QPaintEvent *)
{
    const bool dim = m_mode == ExtraDim;
    const QColor accent = dim ? QColor(150, 130, 255) : QColor(255, 190, 70);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);
    p.setPen(QColor(255, 255, 255, 30));
    p.setBrush(QColor(24, 24, 28, 240));
    p.drawRoundedRect(rect().adjusted(2, 2, -2, -2), 18, 18);

    // icon: crescent for extra dim, sun-like disc for brightness
    p.setPen(Qt::NoPen);
    p.setBrush(accent);
    QPainterPath icon;
    icon.addEllipse(QPointF(36, 34), 11, 11);
    if (dim) {
        QPainterPath cut;
        cut.addEllipse(QPointF(42, 29), 10, 10);
        icon = icon.subtracted(cut);
    }
    p.drawPath(icon);

    QFont font = p.font();
    font.setPointSize(12);
    font.setWeight(QFont::DemiBold);
    p.setFont(font);
    p.setPen(Qt::white);
    p.drawText(QRect(60, 20, 200, 28), Qt::AlignVCenter, dim ? "Extra dim" : "Brightness");
    p.drawText(QRect(220, 20, 96, 28), Qt::AlignRight | Qt::AlignVCenter,
               QString::number(m_percent) + "%");

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 255, 255, 40));
    p.drawRoundedRect(QRect(24, 58, 292, 8), 4, 4);
    p.setBrush(accent);
    p.drawRoundedRect(QRect(24, 58, 292 * m_percent / 100, 8), 4, 4);

    font.setPointSize(9);
    font.setWeight(QFont::Normal);
    p.setFont(font);
    p.setPen(QColor(255, 255, 255, 160));
    p.drawText(QRect(24, 72, 292, 22), Qt::AlignVCenter,
               dim ? "Press Brightness Up to undo" : "At 0%, Brightness Down adds extra dim");
}
