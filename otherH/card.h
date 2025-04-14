#ifndef CARD_H
#define CARD_H

#include "other.h"

class Card : public Other
{
public:
    int counter;
    QString text;

    Card(QString s, int cost, int cool);
    Card(const Card& other);
    int cost;//阳光花费
    int cool;//冷却时间

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void advance(int phase) override;
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent *event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent *event) override;
    void setState(int state);
    void addCard(QList<Card*> cards);
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

private:
    int state;//0选卡牌，1游戏中加入冷却
};

#endif // CARD_H
