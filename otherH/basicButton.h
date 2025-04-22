#ifndef BASICBUTTON_H
#define BASICBUTTON_H
#include "other.h"

class BasicButton : public Other{
public:
    BasicButton();
    virtual ~BasicButton();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    //void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void setImage(QString url);
    void setText(QString text);

protected:
    QPixmap *image;
    int width;
    int height;
    QString text;
};

#endif // BASICBUTTON_H
