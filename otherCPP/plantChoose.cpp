#include "../otherH/plantChoose.h"
#include "otherH/card.h"
#include "otherH/shop.h"

const QMap<QString, int> PlantChoose::map = {{"SunFlower", 0},
                                            {"Peashooter", 1},
                                            {"CherryBomb", 2},
                                            {"WallNut", 3},
                                            {"SnowPea", 4},
                                            {"PotatoMine", 5},
                                            {"Repeater", 6},
                                             {"DoomShroom", 7}};
const QVector<QString> PlantChoose::name = {"SunFlower",
                                            "Peashooter",
                                            "CherryBomb",
                                            "WallNut",
                                            "SnowPea",
                                            "PotatoMine",
                                            "Repeater",
                                            "DoomShroom"};
const QVector<int> PlantChoose::cost = {50, 100, 150, 50, 175, 25, 200, 125};
const QVector<int> PlantChoose::cool = {227, 227, 606, 606, 227, 606, 227, 1000};

PlantChoose::PlantChoose(){
    setZValue(102);
    speed = 100;
    Card *card = nullptr;
    int j = -1;
    for (int i = 0; i < name.size(); ++i)
    {
        if (i % 8 == 0) j++;
        card = new Card(name[i],cost[i],cool[i]);
        card->setParentItem(this);
        card->setPos(47 + 52.8 * i, 74 + 65 * j);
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
    /*
    Shop* shop = qgraphicsitem_cast<Shop*>(scene()->items(QPointF(520, 45)).at(0));//(300, 15)
    if (shop == nullptr) {
        qDebug() << "Shop对象转换失败或未找到";
        return;
    }
    QList<Card*> cards;
    QList<QGraphicsItem*> graphicsItems = childItems();
    for (QGraphicsItem* item : std::as_const(graphicsItems)) {
        if (Card* card = qgraphicsitem_cast<Card*>(item)) {
            cards.append(card);
        } else {
            qWarning() << "Skipping non-Card item at address" << item;
        }
    }
    shop->addCard(cards);
    */

}
