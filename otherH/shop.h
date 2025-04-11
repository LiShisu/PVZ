#ifndef SHOP_H
#define SHOP_H

#include "../plantH/plant.h"
#include "other.h"
#include "card.h"
#include "sun.h"
#include "../plantH/sunflower.h"
#include "../plantH/peashooter.h"
#include "../plantH/cherrybomb.h"
#include "../plantH/wallnut.h"
#include "../plantH/snowpea.h"
#include "../plantH/potatomine.h"
#include "../plantH/repeater.h"
#include "../plantH/doomShroom.h"
#include "../zombieH/basiczombie.h"

class Shop : public Other
{
public:
    int sun;
    Shop();
    Shop(QList<Card*> cards);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void advance(int phase) override;
    void addPlant(QString s, QPointF pos);
    //void setCards(QList<Card> cards);
private:
    int counter;
    int time;
    QList<Card*> cards;
};

#endif // SHOP_H
