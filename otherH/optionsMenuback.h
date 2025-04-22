#ifndef OPTIONSMENUBACK_H
#define OPTIONSMENUBACK_H
#include "other.h"

class OptionsMenuback : public Other{
public:
    OptionsMenuback();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

#endif // OPTIONSMENUBACK_H
