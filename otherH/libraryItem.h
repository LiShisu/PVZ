#ifndef LIBRARYITEM_H
#define LIBRARYITEM_H
#include "other.h"

class LibraryItem : public Other
{
public:
    QString text;
    enum {PLANT,ZOMBIE};

    LibraryItem(QString s,int type);

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

private:
    int type;
};
#endif // LIBRARYITEM_H
