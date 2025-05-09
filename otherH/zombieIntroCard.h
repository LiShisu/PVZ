#ifndef ZOMBIEINTROCARD_H
#define ZOMBIEINTROCARD_H
#include "introCard.h"

class ZombieIntroCard : public IntroCard{
public:
    ZombieIntroCard(QString image,QString Intro);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

#endif // ZOMBIEINTROCARD_H
