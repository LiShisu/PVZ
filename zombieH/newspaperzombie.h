#ifndef NEWSPAPERZOMBIE_H
#define NEWSPAPERZOMBIE_H

#include "zombie.h"

class NewsPaperZombie : public Zombie
{
public:
    NewsPaperZombie();
    void advance(int phase) override;
    // 可以在此添加读报僵尸特有属性（示例）：
private:
    bool hasNewspaper;    // 报纸持有状态
    int newspaperArmor;   // 报纸护甲值
    double enragedSpeed;  // 狂暴后速度
    void loseNewspaper(); // 失去报纸的行为
};

#endif // NEWSPAPERZOMBIE_H
