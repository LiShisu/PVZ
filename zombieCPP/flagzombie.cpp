#include "../zombieH/flagzombie.h"
#include "plantH/plant.h"

FlagZombie::FlagZombie()
{
    hp = 270;
    atk = 100 * 33 / 1000;
    speed = 80.0 * 33 / 1000 / 4.7;
    // 新增速度概率判定（30%概率减速）
    if (rand() % 10 < 3) {  // 10%概率对应 <1，30%对应 <3
        speed *= 0.6;       // 速度变为50%
    }

    if (rand() % 2)
        setMovie(":/images/FlagZombie1.gif");
    else
        setMovie(":/images/FlagZombie.gif");
}

void FlagZombie::advance(int phase)
{
    if (!phase)
        return;
    update();
    if (hp <= 0)
    {
        if (state < 2)
        {
            state = 2;//die
            setMovie(":/images/FlagZombieLostHead.gif");
            setHead(":/images/ZombieHead.gif");
        }
        else if (movie->currentFrameNumber() == movie->frameCount() - 1)
            delete this;//这段代码的作用是检查动画是否播放到了最后一帧，如果是，则删除当前对象。
        /*
         * 1.movie->currentFrameNumber()
         * 作用：返回当前动画播放到的帧编号。
         * 返回值：当前帧的编号，从 0 开始计数。
         * 2.movie->frameCount()
         * 作用：返回动画的总帧数。
         * 返回值：动画的总帧数。
         * 3.movie->currentFrameNumber() == movie->frameCount() - 1
         * 条件判断：检查当前帧是否是动画的最后一帧。
         * 解释：因为帧编号从 0 开始，所以最后一帧的编号是 frameCount() - 1
         */
        return;
    }
    QList<QGraphicsItem *> items = collidingItems();//调用当前图形项的 collidingItems() 方法，获取所有与当前项发生碰撞的图形项。
    if (!items.isEmpty())
    {
        Plant *plant = qgraphicsitem_cast<Plant *>(items[0]);
        plant->hp -= atk;
        if (state != 1)
        {
            state = 1;//1攻击
            setMovie(":/images/FlagZombieAttack.gif");
        }
        return;
    }
    if (state)
    {
        state = 0;//0行走
        if (rand() % 2)
            setMovie(":/images/FlagZombie1.gif");
        else
            setMovie(":/images/FlagZombie.gif");
    }
    setX(x() - speed);
}
