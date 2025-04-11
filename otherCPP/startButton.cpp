#include "otherH/startButton.h"
#include "otherH/shop.h"
#include "otherH/plantChoose.h"

StartButton::StartButton(){
    setZValue(103);
    setImage(":/images/StartButton.png");
    //this->timer = timer;
}

void StartButton::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    //timer->start();
    Shop* shop = qgraphicsitem_cast<Shop*>(scene()->items(QPointF(520, 45)).at(0));//(300, 15)
    if (shop == nullptr) {
        qDebug() << "Shop对象转换失败或未找到";
        return;
    }
    qDebug() << shop->sun;
    QList<QGraphicsItem*> items = shop->childItems();
    foreach (QGraphicsItem* item, items) {
        Card* card = qgraphicsitem_cast<Card*>(item);
        if (card == nullptr) continue;
        card->setState(1);
        qDebug() << card->text;
    }
    PlantChoose* plantChoose = qgraphicsitem_cast<PlantChoose*>(scene()->items(QPointF(150,80)).at(0));
    plantChoose->setState(1);
    delete this;
}

