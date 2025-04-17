#ifndef DOOMSHROOM_H
#define DOOMSHROOM_H
#include "plant.h"

class DoomShroom : public Plant
{
public:
    DoomShroom();
    void advance(int phase) override;
    QRectF boundingRect() const override;
    bool collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const override;
    void setDaytime(int daytime) override;
};

#endif // DOOMSHROOM_H
