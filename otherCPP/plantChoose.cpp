#include "../otherH/plantChoose.h"
#include "otherH/card.h"

const QMap<QString, int> PlantChoose::map = {{"SunFlower", 0},
                                            {"Peashooter", 1},
                                            {"CherryBomb", 2},
                                            {"WallNut", 3},
                                            {"SnowPea", 4},
                                            {"PotatoMine", 5},
                                            {"Repeater", 6},
                                             {"DoomShroom", 7},
                                             {"Chomper",8}};
const QVector<QString> PlantChoose::name = {"SunFlower",
                                            "Peashooter",
                                            "CherryBomb",
                                            "WallNut",
                                            "SnowPea",
                                            "PotatoMine",
                                            "Repeater",
                                            "DoomShroom",
                                            "Chomper"};
const QVector<int> PlantChoose::cost = {50, 100, 150, 50, 175, 25, 200, 125, 150};
const QVector<int> PlantChoose::cool = {227, 227, 606, 606, 227, 606, 227, 1000, 227};//1000

PlantChoose::PlantChoose(){
    setZValue(102);
    speed = 100;
    Card *card = nullptr;
    int j = -1;
    int r = 0;
    for (int i = 0; i < name.size(); ++i,++r)
    {
        if (i % 8 == 0) { j++; r=0;}
        card = new Card(name[i],cost[i],cool[i]);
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
