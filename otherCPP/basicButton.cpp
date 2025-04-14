#include "otherH/basicButton.h"

BasicButton::BasicButton(){
    image = nullptr;
}

BasicButton::~BasicButton(){
    delete image;
    image = nullptr;
}

QRectF BasicButton::boundingRect() const{
    return QRectF(0,0,154,37);
}

void BasicButton::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->drawPixmap(QRect(0,0,154,37),*image);
}

void BasicButton::setImage(QString url){
    if (image != nullptr)
        delete image;
    image = new QPixmap(url);
}
