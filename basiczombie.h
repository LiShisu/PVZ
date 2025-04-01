#ifndef BASICZOMBIE_H
#define BASICZOMBIE_H

#include "zombie.h"

class BasicZombie : public Zombie
{
public:
    BasicZombie();
    void advance(int phase) override;
    /*advance 方法的作用
    作用：advance 方法通常用于在动画或定时器事件中更新图形项的状态，例如移动位置、改变外观等。
            参数：phase 是一个整数，表示当前的阶段。通常有两个阶段：
                phase == 0：用于设置动画的逻辑，例如计算新的位置。
        phase == 1：用于实际更新图形项的状态，例如移动到新位置。*/
};

#endif // BASICZOMBIE_H
