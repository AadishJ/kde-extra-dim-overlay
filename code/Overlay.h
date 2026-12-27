#pragma once
#include <QWidget>

class Overlay : public QWidget {
public:
    explicit Overlay(QScreen *screen);
    void setAlpha(int alpha); // 0 hides the overlay
protected:
    void paintEvent(QPaintEvent *) override;
private:
    int m_alpha = 0;
};
