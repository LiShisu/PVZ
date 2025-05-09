#ifndef PLANTINTROCARD_H
#define PLANTINTROCARD_H
#include "introCard.h"

class PlantIntroCard : public IntroCard{
public:
    PlantIntroCard(QString image,QString Intro);
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

#endif // PLANTINTROCARD_H
