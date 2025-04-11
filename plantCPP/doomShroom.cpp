#include "../plantH/DoomShroom.h"
/*
 * state = 0,正常；1，睡觉；2，爆炸
 *
 */

DoomShroom::DoomShroom(){
    atk = 25;
    hp = 300;
    time = int(1.4 * 1000 / 33);
    setMovie(":/images/DoomShroom.gif");
}
QRectF DoomShroom::boundingRect() const
{
    return state == 2 ? QRectF(-70, -70, 140, 140) : Plant::boundingRect();
}

void DoomShroom::advance(int phase){
    if (!phase)
        return;
    update();
    if (hp <= 0)
        delete this;
    else if (state == 0 && daytime == 0)//状态正常并且白天,睡觉
    {
        state = 1;
        setMovie(":/images/DoomShroomSleep.gif");
    }
    else if (state == 0 && ++counter >= time)
    {
        counter = 0;
        QList<QGraphicsItem *> items = collidingItems();
        if (!items.isEmpty())
        {
            state = 2;
            setMovie(":/images/DoomShroomBeginBoom.gif");
            foreach (QGraphicsItem *item, items)
            {
                Zombie *zombie = qgraphicsitem_cast<Zombie *>(item);
                zombie->hp -= atk;
                if (zombie->hp <= 0)
                    delete zombie;
            }
        }
    }
    else if (state == 2 && movie->currentFrameNumber() == movie->frameCount() - 1){
        setMovie(":/images/Boom.gif");
        delete this;
    }
}
bool DoomShroom::collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const
{
    Q_UNUSED(mode)
    return other->type() == Zombie::Type && qFuzzyCompare(other->y(), y()) && qAbs(other->x() - x()) < 50;
}
