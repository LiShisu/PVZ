#include "sceneH/zomieLibrary.h"
#include "otherH/libraryItem.h"
#include "otherH/backButton.h"

const QMap<QString,int> ZombieLibrary::map = {{"BasicZombie", 0},
                                              {"NewsPaperZombie", 1},
                                              {"FlagZombie", 2},
                                              {"ConeZombie", 3},
                                              {"BucketZombie", 4},
                                              {"ScreenZombie", 5},
                                              {"PoleVaultingZombie", 6},
                                              {"FootballZombie", 7}
                                              };
const QVector<QString> ZombieLibrary::name = {  "BasicZombie",
                                                "NewsPaperZombie",
                                                "FlagZombie",
                                                "ConeZombie",
                                                "BucketZombie",
                                                "ScreenZombie",
                                                "PoleVaultingZombie",
                                                "FootballZombie"};
const QVector<QString> ZombieLibrary::introduction = {
    "普通僵尸:\n基础属性：\n耐久：270点\n速度：约3.7秒\n攻击：100点/秒\n特点：最基础的僵尸单位，无特殊技能。",
    "读报僵尸:\n基础属性：\n耐久：20点\n速度：报纸存在时0.19格\n攻击：6点/秒\n特点：报纸被摧毁后进入愤怒状态，移速和攻击力提升。",
    "旗帜僵尸:\n基础属性：\n耐久：与普通僵尸相同（一代270点，二代185点）\n速度：略快于普通僵尸3\n特点：手持旗帜，标志着一大波僵尸即将到来。",
    "路障僵尸:\n基础属性：\n耐久：640点（含路障）\n速度：与普通僵尸相同。\n特点：头戴路障提供额外防护，路障被摧毁后变为普通僵尸。",
    "铁桶僵尸:\n基础属性：\n耐久：1370点（含铁桶）\n速度：与普通僵尸相同。\n特点：头戴铁桶，防御力极高，铁桶被摧毁后耐久大幅下降。",
    "铁栅门僵尸：\n耐久：铁门1100点，本体270点）。\n攻击：啃食植物时每秒造成100点伤害。\n移速：约3.7秒/格。",
    "撑杆僵尸:\n基础属性：\n耐久：500点\n速度：跳跃前较慢，跳跃后提升（可跳过植物）\n特点：\n持撑杆跳跃过第一个植物，落地后移速加快。",
    "橄榄球僵尸:\n基础属性：\n耐久：1670点（含头盔）\n速度：3.10格/秒（约为普通僵尸的2倍）\n特点：高防御、高速度，头盔可抵挡大部分伤害。"
};

ZombieLibrary::ZombieLibrary(QObject *parent):Scene(parent){
    setMap("AlmanacZombieBack.jpg");
    setSound("plantsgarden");

    BackButton *back = new BackButton(MainWindow::LIBRARY);
    back->setPos(20,540);
    addItem(back);

    LibraryItem *card = nullptr;
    int j = -1;
    int r = 0;
    for (int i = 0; i < name.size(); ++i,++r)
    {
        if (i % 4 == 0) { j++; r=0;}
        card = new LibraryItem(name[i],LibraryItem::ZOMBIE);
        addItem(card);
        card->setPos(30 + 75 * r, 100 + 85 * j);
        QTransform transform;
        transform.scale(2.2, 2);
        card->setTransform(transform);
    }


}
