#include "Overlay.h"
#include <LayerShellQt/window.h>
#include <QPainter>
#include <QScreen>
#include <QWindow>

Overlay::Overlay(QScreen *screen)
{
    setWindowFlags(Qt::FramelessWindowHint | Qt::Tool | Qt::WindowTransparentForInput);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_TransparentForMouseEvents);
    setAttribute(Qt::WA_ShowWithoutActivating);
    resize(screen->geometry().size());
    createWinId();
    windowHandle()->setScreen(screen);

    auto *layer = LayerShellQt::Window::get(windowHandle());
    LayerShellQt::Window::Anchors anchors;
    anchors |= LayerShellQt::Window::AnchorTop;
    anchors |= LayerShellQt::Window::AnchorBottom;
    anchors |= LayerShellQt::Window::AnchorLeft;
    anchors |= LayerShellQt::Window::AnchorRight;
    layer->setAnchors(anchors);
    layer->setLayer(LayerShellQt::Window::LayerOverlay);
    layer->setExclusiveZone(-1);
    layer->setKeyboardInteractivity(LayerShellQt::Window::KeyboardInteractivityNone);
    layer->setScope("kde-extra-dim-overlay");
}

void Overlay::setAlpha(int alpha)
{
    m_alpha = alpha;
    setVisible(alpha > 0);
    update();
}

void Overlay::paintEvent(QPaintEvent *)
{
    QPainter(this).fillRect(rect(), QColor(0, 0, 0, m_alpha));
}
