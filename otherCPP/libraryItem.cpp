#include "otherH/libraryItem.h"
#include "otherH/introCard.h"
#include "otherH/plantIntroCard.h"
#include "otherH/zombieIntroCard.h"
#include "sceneH/plantLibrary.h"
#include "sceneH/zomieLibrary.h"

LibraryItem::LibraryItem(QString s,int type){
    text = s;
    this->type = type;
    //setFlag(QGraphicsItem::ItemIsSelectable, true);
    setAcceptHoverEvents(true);
}

QRectF LibraryItem::boundingRect() const{
    return QRectF(0, 0, 50, 50);
}

void LibraryItem::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawPixmap(QRect(0, 0, 50, 50), QPixmap(":/images/" + text + ".png"));
    painter->setPen(Qt::NoPen);
/*
    if (!isSelected()) return;
    QBrush brush(QColor(0, 0, 0, 100));
    painter->setBrush(brush);
    if (type == PLANT)
        painter->drawRect(QRectF(0, 0, 50, 50));
    else
        painter->drawRect(QRectF(10, 0, 30, 50));
*/
}

void LibraryItem::mousePressEvent(QGraphicsSceneMouseEvent *event){
    //setSelected(!isSelected());
    event->accept();
    IntroCard *introCard = nullptr;
    if (!(scene()->items(QPointF(530,80))).empty())
    {
        introCard = qgraphicsitem_cast<IntroCard *>(scene()->items(QPointF(530,80)).at(0));
        delete introCard;
        introCard = nullptr;
    }
    if (type == PLANT){
        introCard = new PlantIntroCard(text,PlantLibrary::introduction[PlantLibrary::map[text]]);
    }else{
        introCard = new ZombieIntroCard(text,ZombieLibrary::introduction[ZombieLibrary::map[text]]);
    }
    introCard->setPos(530,80);
    scene()->addItem(introCard);
}

void LibraryItem::hoverEnterEvent(QGraphicsSceneHoverEvent* event){
    setScale(1.2);
    QGraphicsItem::hoverEnterEvent(event);
    update();
}

void LibraryItem::hoverLeaveEvent(QGraphicsSceneHoverEvent* event){
    setScale(1.0);
    QGraphicsItem::hoverLeaveEvent(event);
    update();
}
