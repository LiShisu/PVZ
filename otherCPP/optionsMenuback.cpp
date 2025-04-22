#include "otherH/optionsMenuback.h"
#include "otherH/backButton.h"

OptionsMenuback::OptionsMenuback(){
    BackButton *back = new BackButton;
    back->setPos(137,161);
    back->setParentItem(this);
}

QRectF OptionsMenuback::boundingRect() const{
    return QRectF(0,0,412,483);
}

void OptionsMenuback::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawPixmap(boundingRect(), QPixmap(":/images/OptionsMenuback.png"),QRectF(0,0,0,0));
}
