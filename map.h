#ifndef BLOCK_H
#define BLOCK_H

#include "other.h"
#include "plant.h"
#include "shop.h"
#include "shovel.h"
#include <QGraphicsSceneDragDropEvent>

class Map : public Other
{
public:
    Map();
    enum {ONE=130,TWO=130+98,THREE=130+98*2,FOUR=130+98*3,FIVE=130+98*4};
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void dragEnterEvent(QGraphicsSceneDragDropEvent *event) override;
    void dragLeaveEvent(QGraphicsSceneDragDropEvent *event) override;
    void dropEvent(QGraphicsSceneDragDropEvent *event) override;
    void setPosZ(QGraphicsItem* item,QPointF pos);
private:
    bool dragOver;
};

#endif // BLOCK_H
