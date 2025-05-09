#include "sceneH/plantLibrary.h"
#include "otherH/libraryItem.h"
#include "otherH/backButton.h"

const QMap<QString, int> PlantLibrary::map = {{"SunFlower", 0},
                                             {"Peashooter", 1},
                                             {"CherryBomb", 2},
                                             {"WallNut", 3},
                                             {"SnowPea", 4},
                                             {"PotatoMine", 5},
                                             {"Repeater", 6},
                                             {"DoomShroom", 7},
                                             {"Chomper",8}};
const QVector<QString> PlantLibrary::name = {"SunFlower",
                                            "Peashooter",
                                            "CherryBomb",
                                            "WallNut",
                                            "SnowPea",
                                            "PotatoMine",
                                            "Repeater",
                                            "DoomShroom",
                                            "Chomper"};
const QVector<int> PlantLibrary::cost = {50, 100, 150, 50, 175, 25, 200, 125, 150};
const QVector<int> PlantLibrary::cool = {227, 227, 606, 606, 227, 606, 227, 1000, 227};
const QVector<QString> PlantLibrary::introduction = {
    "向日葵:\n阳光消耗：50\n冷却时间：7.5秒\n耐久：300\n功能：每24秒生产25阳光（白天关卡）。\n特点：游戏经济核心，优先种植以保障资源供应。\n策略：开局快速种植2-4株，后排保护；夜晚/泳池关卡需搭配“阳光菇”。",
    "豌豆射手:\n阳光消耗：100\n冷却时间：7.5秒\n耐久：300\n伤害：每发20（普通攻击）\n攻击间隔：1.4秒/发\n特点：基础远程单位，直线攻击。\n策略：早期关卡主力，后排输出；搭配寒冰射手或火炬树桩增强效果",
    "樱桃炸弹:\n阳光消耗：150\n冷却时间：30秒\n耐久：300\n伤害：1800（3x3范围爆炸）\n特点：一次性清屏神器，瞬发高伤。\n策略：紧急时消灭扎堆僵尸（如铁桶、橄榄球僵尸），需预判位置种植。",
    "坚果墙:\n阳光消耗：50\n冷却时间：30秒\n耐久：4000\n特点：超高防御单位，无攻击能力。\n策略：拖延僵尸推进，放置于前排；受损后可用南瓜头修补。",
    "寒冰射手:\n阳光消耗：175\n冷却时间：7.5秒\n耐久：300\n伤害：20/发，附带减速（降低40%移速，持续10秒）。\n特点：减速控场，与火焰豌豆冲突。\n策略：对抗快速僵尸（如撑杆跳），搭配输出植物形成攻防链。",
    "土豆地雷:\n阳光消耗：25\n冷却时间：30秒\n耐久：300\n伤害：1800（小范围爆炸）\n特点：需15秒准备，触发后消失。\n策略：开局省钱拖延僵尸，埋于前排应对第一波攻势。",
    "双重射手:\n阳光消耗：200\n冷却时间：7.5秒\n耐久：300\n伤害：20x2/次（连续两发豌豆）\n攻击间隔：1.4秒/轮\n特点：双倍火力，性价比低于单发+火炬组合。\n策略：中前期过渡使用，后排输出位优先。",
    "末日菇:\n阳光消耗：125（需咖啡豆唤醒）\n冷却时间：50秒\n耐久：300\n伤害：1800（全屏爆炸，自身消失并留下弹坑）\n特点：夜间版“樱桃炸弹”，弹坑持续180秒无法种植。\n策略：危机时刻清场，夜间关卡主力；弹坑区域可后期用“荷叶”覆盖。",
    "食人花:\n阳光消耗：150\n冷却时间：7.5秒\n耐久：300\n伤害：秒杀普通僵尸（除巨人）\n咀嚼时间：42秒（期间无法行动）\n特点：近战单体秒杀，高风险高回报。\n策略：配合坚果墙使用，保护其消化期间安全；慎防被多个僵尸突破。"

};

PlantLibrary::PlantLibrary(QObject *parent):Scene(parent){
    setMap("AlmanacPlantBack.jpg");
    setSound("plantsgarden");

    BackButton *back = new BackButton(MainWindow::LIBRARY);
    back->setPos(20,540);
    addItem(back);

    LibraryItem *card = nullptr;
    int j = -1;
    int r = 0;
    for (int i = 0; i < name.size(); ++i,++r)
    {
        if (i % 8 == 0) { j++; r=0;}
        card = new LibraryItem(name[i],LibraryItem::PLANT);
        addItem(card);
        card->setPos(34 + 59 * r, 100 + 76 * j);
    }

}
