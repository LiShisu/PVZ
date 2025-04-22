#include "otherH/startButton.h"
#include "otherH/shop.h"
#include "otherH/plantChoose.h"
#include "sceneH/scenePlay.h"
#include "otherH/button.h"

StartButton::StartButton(){
    setZValue(103);
    setImage(":/images/StartButton.png");
    //this->timer = timer;
}

void StartButton::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    //timer->start();
    Button* button = qgraphicsitem_cast<Button*>(scene()->items(QPointF(970, 20)).at(0));
    if (button == nullptr) {
        qDebug() << "Shop对象转换失败或未找到";
        return;
    }
    button->setFlag(true);
    Shop* shop = qgraphicsitem_cast<Shop*>(scene()->items(QPointF(300,15)).at(0));
    if (shop == nullptr) {
        qDebug() << "Shop对象转换失败或未找到";
        return;
    }
    //qDebug() << shop->sun;
    shop->setState(1);
    QList<QGraphicsItem*> items = shop->childItems();
    foreach (QGraphicsItem* item, items) {
        Card* card = qgraphicsitem_cast<Card*>(item);
        if (card == nullptr) continue;
        card->setState(1);
        //qDebug() << card->text;
    }
    PlantChoose* plantChoose = qgraphicsitem_cast<PlantChoose*>(scene()->items(QPointF(150,80)).at(0));
    if (plantChoose == nullptr) {
        qDebug() << "PlantChoose对象转换失败或未找到";
        return;
    }
    ScenePlay* scenePlay = qobject_cast<ScenePlay*>(scene());
    scenePlay->setState(1);
    delete plantChoose;
    //plantChoose->setState(1);
    delete this;
}

