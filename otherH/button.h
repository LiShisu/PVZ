#ifndef BUTTON_H
#define BUTTON_H

#include <QTimer>
#include <QSoundEffect>
#include "basicButton.h"
#include <QMediaPlayer>

class Button : public BasicButton
{
public:
    Button(QMediaPlayer *s, QTimer *t);
    Button(const Button& other);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void setFlag(bool flag);
private:
    QMediaPlayer *sound;
    QTimer *timer;
    bool flag;
};

#endif // BUTTON_H
