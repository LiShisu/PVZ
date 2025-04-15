#include "../zombieH/polevaultingzombie.h"
#include "../plantH/plant.h"
#include <QGraphicsScene>
#include <QTimer>

PoleVaultingZombie::PoleVaultingZombie()
{
    // 基础属性
    hp = 350;        // 比普通僵尸更高的血量
    atk = 100 * 33 / 1000;
    speed = 80.0 * 33 / 1000 / 4.7;  // 初始较快速度

    // 撑杆特性
    hasstick = true;
    stickspeed = speed;
    speed =stickspeed *2.0;    // 跳跃后的加速

    // 初始动画
    setMovie(":/images/PoleVaultingZombieWalk.gif");
}

void PoleVaultingZombie::advance(int phase)
{
    if (!phase) return;
    update();

    // 死亡处理
    if (hp <= 0) {
        if (state < 2) {
            state = 2;
            // 死亡动画
            setMovie(":/images/PoleVaultingZombieDie.gif");
            setHead(":/images/PoleVaultingZombieHead.gif");
        } else if (movie->currentFrameNumber() == movie->frameCount() - 1) {
            delete this;
        }
        return;
    }

    // 碰撞检测
    QList<QGraphicsItem *> items = collidingItems();
    if (!items.isEmpty()) {
        Plant *plant = qgraphicsitem_cast<Plant *>(items[0]);

        if (hasstick) {
            // 撑杆跳跃逻辑
            hasstick = false;
            speed = stickspeed;  // 加速移动
            setX(plant->x() - 50);  // 跳过植物
            setMovie(":/images/PoleVaultingJump.gif");
            setMovie(":/images/PoleVaultingJump1.gif");
            // 跳跃动画


            // 延迟恢复行走状态
            QTimer::singleShot(500,[this] {  // 显式捕获 this
                if (this) {  // 检查对象是否存活
                    setMovie(":/images/PoleVaultingZombieWalk1.gif");
                    state = 0;
                }
            });
            return;
        } else {
            // 正常攻击
            plant->hp -= atk;
            if (state != 1) {
                state = 1;
                setMovie(":/images/PoleVaultingZombieAttack.gif");
            }
            return;
        }
    }

    // 状态恢复
    if (state) {  // 无撑杆时恢复行走
        state = 0;
        setMovie(hasstick ? ":/images/PoleVaultingZombieWalk"
               : ":/images/PoleVaultingZombieWalk1"  );
    }

    setX(x() - speed);
}
