#include "../plantH/DoomShroom.h"
/*
 * state = 0,正常；1，睡觉；2，爆炸
 *
 */

DoomShroom::DoomShroom(){
    atk = 18000;
    hp = 300;
    setMovie(":/images/DoomShroom.gif");
}
QRectF DoomShroom::boundingRect() const
{
    return state == 2 ? QRectF(-150, -150, 300, 300) : Plant::boundingRect();
}

void DoomShroom::advance(int phase){
    if (!phase)
        return;
    update();
    if (hp <= 0){
        delete this;
        return;
    }
    if (state == 0 && movie->currentFrameNumber() == movie->frameCount() - 1)
    {
        QList<QGraphicsItem *> items = collidingItems();
        state = 2;
        setMovie(":/images/Boom.gif");
        foreach (QGraphicsItem *item, items)
        {
            Zombie *zombie = qgraphicsitem_cast<Zombie *>(item);
            zombie->hp -= atk;
            if (zombie->hp <= 0)
            {
                zombie->state = 3;
                zombie->setMovie(":/images/BoomDie.gif");
            }
        }
    }
    else if (state == 2 && movie->currentFrameNumber() == movie->frameCount() - 1){
        delete this;
    }
}
bool DoomShroom::collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const
{
    Q_UNUSED(mode)
    return other->type() == Zombie::Type && QLineF(pos(), other->pos()).length() < 240;
}

void DoomShroom::setDaytime(int d){
    daytime=d;
    if (d == 0){
        setMovie(":/images/DoomShroomSleep.gif");
        state = 1;
    }else{
        setMovie(":/images/DoomShroomBeginBoom.gif");
        state = 0;
    }
}
