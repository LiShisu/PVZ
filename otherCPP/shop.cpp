#include "../otherH/shop.h"
#include "otherH/map.h"
#include "otherH/plantChoose.h"

Shop::Shop()
{
    sun = 200;
    counter = 0;
    index = 0;
    state = 0;
    time = int(7.0 * 1000 / 33);
}

Shop::~Shop() {
    qDeleteAll(activeCards); // 自动释放所有卡片内存
}

/*
Shop::Shop(QList<Card*> c){
    sun = 200;
    counter = 0;
    index = 0;
    state = 0;
    time = int(7.0 * 1000 / 33);
    this->cards = c;
    Card *card = nullptr;
    for (int i = 0; i < cards.size(); ++i)
    {
        card = new Card(*cards[i]);
        card->setParentItem(this);
        card->setPos(-160 + 65 * i, -2);
    }
}
*/

QRectF Shop::boundingRect() const
{
    return QRectF(-270, -45, 540, 90);
}

void Shop::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawPixmap(QRect(-270, -45, 540, 90), QPixmap(":/images/ChooserBackground.png"));
    QFont font;
    int fontId = QFontDatabase::addApplicationFont(":/fonts/PublicPixel.otf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    font.setPointSizeF(10);
    font.setFamily(fontFamilies[0]);
    painter->setFont(font);
    painter->setPen(*new QColor(0,0,0));
    painter->drawText(QRectF(-255, 18, 50, 22), Qt::AlignCenter, QString::number(sun));
    painter->drawPoint(-220, 0);
}

void Shop::advance(int phase)
{
    if (!phase)
        return;
    update();
    if (state == 0) return;
    if (++counter >= time)
    {
        counter = 0;
        scene()->addItem(new Sun);
    }
}

void Shop::addPlant(QString s, QPointF pos)
{
    QList<QGraphicsItem *> items = scene()->items(pos);
    foreach (QGraphicsItem *item, items)
        if (item->type() == Plant::Type)
            return;
    Map* m = qgraphicsitem_cast<Map*>(scene()->items(QPointF(618, 326)).at(0));
    sun -= PlantChoose::cost[PlantChoose::map[s]];
    Plant *plant = nullptr;
    switch (PlantChoose::map[s])
    {
    case 0:
        plant = new SunFlower; break;
    case 1:
        plant = new Peashooter; break;
    case 2:
        plant = new CherryBomb; break;
    case 3:
        plant = new WallNut; break;
    case 4:
        plant = new SnowPea; break;
    case 5:
        plant = new PotatoMine; break;
    case 6:
        plant = new Repeater; break;
    case 7:
        plant = new DoomShroom; break;
    }
    if (plant == nullptr) return;
    plant->setPos(pos);
    scene()->addItem(plant);
    m->setPosZ(plant,pos);
    QList<QGraphicsItem *> child = childItems();
    foreach (QGraphicsItem *item, child)
    {
        Card *card = qgraphicsitem_cast<Card *>(item);
        if (card->text == s)
            card->counter = 0;
    }
    counter = 0;
}

/*
void Shop::addCard(const Card& other){
    if (index >= 8) return;
    Card *card = nullptr;
    card = new Card(other);
    card->setParentItem(this);
    card->setPos(-163 + 57 * index, -2);
    ++index;
    qDebug() << index;
}

void Shop::removeCard(QString name){
    QList<QGraphicsItem*> items = childItems();
    foreach (QGraphicsItem* item, items) {
        Card* card = qgraphicsitem_cast<Card*>(item);
        if (card == nullptr) continue;
        if (card->text == name){
            delete card;
            card = nullptr;
            --index;
        }
        //qDebug() << card->text;
    }
}
*/
void Shop::addCard(const Card& other) {
    if (activeCards.size() >= 8) {
        qDebug() << "卡槽已满！";
        return;
    }

    Card* card = new Card(other);
    card->setParentItem(this);
    activeCards.append(card); // 添加到列表

    // 动态计算位置
    rearrangeCards();
}
/*
void Shop::removeCard(QString name) {
    for (int i = 0; i < activeCards.size(); ++i) {
        Card* card = activeCards[i];
        if (card->text == name) {
            activeCards.removeAt(i);
            delete card;
            rearrangeCards(); // 重新排列剩余卡片
            break; // 只删除第一个匹配项（根据需求调整）
        }
    }
}
*/
void Shop::removeCard(QString name) {
    for (int i = 0; i < activeCards.size(); ++i) {
        if (activeCards[i]->text == name) {
            Card* toRemove = activeCards.takeAt(i); // 从列表移除
            delete toRemove; // 安全删除
            rearrangeCards();
            break;
        }
    }
}

void Shop::rearrangeCards() {
    qDebug() << this->pos();
    qDebug()<<this->scenePos();
    qDebug()<<this->mapToScene(this->boundingRect().topLeft());
    const int startX = -163;
    const int spacing = 56;

    for (int i = 0; i < activeCards.size(); ++i) {
        activeCards[i]->setPos(startX + spacing * i, -2);
    }
}

void Shop::setState(int state){
    this->state = state;
}
