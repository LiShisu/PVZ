#include "../otherH/plantChoose.h"
#include "otherH/card.h"
#include "sceneH/plantLibrary.h"


PlantChoose::PlantChoose(){
    setZValue(102);
    speed = 100;
    Card *card = nullptr;
    int j = -1;
    int r = 0;
    for (int i = 0; i < PlantLibrary::name.size(); ++i,++r)
    {
        if (i % 8 == 0) { j++; r=0;}
        card = new Card(PlantLibrary::name[i],PlantLibrary::cost[i],PlantLibrary::cool[i]);
        card->setParentItem(this);
        card->setPos(47 + 52.8 * r, 74 + 75 * j);
        // 水平缩放 80%，垂直缩放 60%
        QTransform transform;
        transform.scale(0.8, 0.9);
        card->setTransform(transform);
    }
}

QRectF PlantChoose::boundingRect() const{
    return QRectF(0, 0, 465, 520);
}

void PlantChoose::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawPixmap(QRect(0, 0, 465, 520), QPixmap(":/images/PanelBackground.png"));
}

void PlantChoose::advance(int phase){
    if (!phase)
        return;
    update();
}
