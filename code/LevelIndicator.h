#pragma once
#include <QTimer>
#include <QWidget>

class LevelIndicator : public QWidget {
public:
    enum Mode { Brightness, ExtraDim };
    explicit LevelIndicator(QScreen *screen);
    void showLevel(Mode mode, int percent);
protected:
    void paintEvent(QPaintEvent *) override;
private:
    QTimer m_hide;
    Mode m_mode = Brightness;
    int m_percent = 0;
};
