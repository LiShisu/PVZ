#ifndef CHOMPER_H
#define CHOMPER_H

#include"plant.h"
#include "../zombieH/zombie.h"

class Chomper : public Plant
{
   // Q_OBJECT
public:
    Chomper();
    void advance(int phase) override;
    bool collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const override;

};

#endif // CHOMPER_H
