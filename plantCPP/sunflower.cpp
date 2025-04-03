#include "../plantH/sunflower.h"
#include <QDebug>
#include "../otherH/sun.h"

SunFlower::SunFlower()
{
    hp = 300;
    time = int(10.0 * 1000 / 33);//技能冷却时间
    setMovie(":/images/SunFlower.gif");
}

void SunFlower::advance(int phase)
{
    if (!phase)
        return;
    update();
    if (hp <= 0)//如果向日葵的生命值为 0，则删除它。
        delete this;
    else if (++counter >= time)// 如果计数器超过时间间隔
    {
        counter = 0;// 重置计数器
        scene()->addItem(new Sun(pos()));// 在当前位置生成一个阳光
    }
}

/*
 * scene() 是一个方法，通常属于 QGraphicsItem 或其子类（比如 QGraphicsPixmapItem 或自定义的图形项类）,
 * 它的作用是返回当前图形项所在的 QGraphicsScene 对象。
 * QGraphicsScene 是 Qt 中用于管理图形项（QGraphicsItem）的容器。它就像是一个画布，所有图形项都在这个画布上绘制。
 * QGraphicsItem 是所有图形项的基类，表示场景中的一个可绘制对象。
 * SunFlower 可能是一个继承自 QGraphicsItem 的类，因此它可以通过 scene() 方法获取它所在的场景。
 */

