// newspaperzombie.cpp
#include "../zombieH/newspaperzombie.h"
#include "plantH/plant.h"

NewsPaperZombie::NewsPaperZombie() :
    hasNewspaper(true),
    newspaperArmor(200),  // 报纸提供200点额外护甲
    enragedSpeed(2.0)     // 狂暴后速度加倍
{
    hp = 270 + newspaperArmor;  // 总血量=本体270+报纸200
    atk = 100 * 33 / 1000;
    speed = 80.0 * 33/1000/4.7;

    // 初始动画为持报纸行走
    setMovie(":/images/NewsPaperZombieWalk.gif");
}

void NewsPaperZombie::loseNewspaper()
{
    state = 2;
    hasNewspaper = false;
    speed *= enragedSpeed;    // 速度翻倍
    atk *= 1.5;               // 攻击力提升50%
    setMovie(":/images/NewspaperLost.gif");
    //setMovie(":/images/EnragedZombieWalk.gif");  // 切换狂暴动画

}

void NewsPaperZombie::advance(int phase)
{
    if (!phase) return;
    update();

    // 血量检测（触发狂暴）
    if (hasNewspaper && hp <= newspaperArmor && state < 2) {
        loseNewspaper();
        return;
    }

    // 死亡处理（使用独立动画）
    if (hp <= 0) {
        if (state < 3) {
            state = 3;
            setMovie(":/images/NewsPaperZombieDie.gif");
            setHead(":/images/ZombieHead.gif");
        } else if (movie->currentFrameNumber() == movie->frameCount()-1) {
            scene()->removeItem(this);
            delete this;
        }
        return;
    }

    // 碰撞攻击（狂暴后使用不同攻击动画）
    QList<QGraphicsItem*> items = collidingItems();
    if (!items.isEmpty()) {
        Plant* plant = qgraphicsitem_cast<Plant*>(items[0]);
        plant->hp -= atk;

        if (state != 1) {
            if (movie->currentFrameNumber() != movie->frameCount()-1) return;
            state = 1;
            setMovie(hasNewspaper ? ":/images/NewsPaperZombieAttack.gif"
                                  : ":/images/EnragedZombieAttack.gif");
        }
        return;
    }

    // 状态恢复
    if (state) {
        if (movie->currentFrameNumber() != movie->frameCount()-1) return;
        state = 0;
        setMovie(hasNewspaper ? ":/images/NewsPaperZombieWalk.gif"
                              : ":/images/EnragedZombieWalk.gif");
    }

    setX(x() - speed);
}
