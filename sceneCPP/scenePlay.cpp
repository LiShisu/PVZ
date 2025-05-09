#include "sceneH/scenePlay.h"
#include "otherH/shop.h"
#include "otherH/shovel.h"
#include "otherH/button.h"
#include "otherH/map.h"
#include "otherH/mower.h"
#include "zombieH/basiczombie.h"
#include "zombieH/conezombie.h"
#include "zombieH/bucketzombie.h"
#include "zombieH/screenzombie.h"
#include "otherH/startButton.h"
#include "otherH/plantChoose.h"
#include "zombieH/footballzombie.h"
#include "zombieH/flagzombie.h"
#include "zombieH/newspaperzombie.h"
#include "zombieH/polevaultingzombie.h"


ScenePlay::ScenePlay(QString mapName,QObject *parent) : Scene(parent){
    setSound("awooga");
    setMap(mapName+".jpg");
    setSceneRect(150, 0, 900, 600);
    countDown = 180*1000/33;
    zombieNum = 1;

    timer = new QTimer;
    timer->start(33);

    if (mapName == "map0")
        daytime=true;
    else
        daytime=false;

    state = 0;
    Shop *shop = new Shop;
    shop->setPos(520, 45);
    addItem(shop);
    PlantChoose *choose = new PlantChoose;
    choose->setPos(150,80);
    addItem(choose);
    StartButton *startButton = new StartButton;
    startButton->setPos(306,547);
    addItem(startButton);
    Shovel *shovel = new Shovel;
    shovel->setPos(830, 40);
    addItem(shovel);
    Button *button = new Button(sound, timer);
    button->setPos(970, 20);
    addItem(button);
    Map *map = new Map;
    map->setPos(618, 326);
    addItem(map);

    for (int i = 0; i < 5; ++i)
    {
        Mower *mower = new Mower;
        mower->setPos(210, 130 + 98 * i);
        addItem(mower);
    } 

    connect(timer, &QTimer::timeout, this, &QGraphicsScene::advance);
    //作用：将定时器的 timeout 信号连接到场景的 advance 方法。
    //效果：定时器超时时，场景中的所有项都会调用 advance 方法，更新它们的状态。
    connect(timer, &QTimer::timeout, this, &ScenePlay::addZombie);
    connect(timer, &QTimer::timeout, this, &ScenePlay::checkLose);
    connect(timer, &QTimer::timeout, this, &ScenePlay::checkWin);

    connect(sound, &QMediaPlayer::positionChanged, this, [&](qint64 position)
            {
                if (position >= sound->duration())
                {
                    // 开场音效播放完毕，开始播放背景音乐
                    setSound("Faster");
                    sound->play();
                    disconnect(sound, &QMediaPlayer::positionChanged, this, nullptr);
                }
            });
}

ScenePlay::~ScenePlay(){
    delete timer;
    timer = nullptr;
}

void ScenePlay::addZombie()
{
    if (state == 0 || zombieNum == 0) return;

    static int low = 4;
    static int high = 8;
    static int maxtime = 20 * 1000 / 33;
    static int time = maxtime / 2;
    static int counter = 0;
    if (++counter >= time)
    {
        if (++low > high)
        {
            maxtime /= 1.3;
            high *= 2;
        }
        counter = 0;
        time = rand() % (2 * maxtime / 3) + maxtime / 3;
        int type = rand() % 100;
        int i = rand() % 5;
        Zombie *zombie;
        if (type < 30)
            zombie = new BasicZombie;
        else if (type < 40)
            zombie = new NewsPaperZombie;
        else if (type < 55)
            zombie = new FlagZombie;
        else if (type < 60)
            zombie = new ConeZombie;
        else if (type < 70)
            zombie = new BucketZombie;
        else if (type < 80)
            zombie = new ScreenZombie;
        else if (type < 90)
            zombie = new PoleVaultingZombie;
        else
            zombie = new FootballZombie;
        QPointF pos(1028, 130 + 98 * i);
        zombie->setPos(pos);
        Map* m = qgraphicsitem_cast<Map*>(items(QPointF(618, 326)).at(0));
        m->setPosZ(zombie,pos);
        addItem(zombie);
        zombieNum--;
        update();
    }
}

void ScenePlay::checkLose()
{
    static int time = 1 * 1000 / 33;
    static int counter = 0;
    Button* button = qgraphicsitem_cast<Button *>(items(QPointF(970, 20)).at(0));
    if (++counter >= time)
    {
        counter = 0;
        const QList<QGraphicsItem *> items = this->items();
        foreach (QGraphicsItem *item, items)
            if (item->type() == Zombie::Type && item->x() < 200)
            {
                QPixmap lose(":/images/ZombiesWon.png");
                QGraphicsItem *item = addPixmap(lose);
                item->setPos(336, 92);
                item->setZValue(101);
                addItem(item);
                advance();
                timer->stop();
                button->setFlag(false);
                sound->setSource(QUrl("qrc:/audio/losemusic.mp3"));
                sound->setLoops(QMediaPlayer::Once);
                sound->play();
                return;
            }
    }
}

void ScenePlay::checkWin()
{
    if (zombieNum != 0) return;

    static int time = 1 * 1000 / 33;
    static int counter = 0;
    Button* button = qgraphicsitem_cast<Button *>(items(QPointF(970, 20)).at(0));
    if (++counter >= time)
    {
        counter = 0;
        const QList<QGraphicsItem *> items = this->items();
        foreach (QGraphicsItem *item, items)
            if (item->type() == Zombie::Type)
                return;
        QPixmap win(":/images/GameVictory.png");
        QGraphicsItem *item = addPixmap(win.scaled(400,250));
        item->setPos(350, 100);
        item->setZValue(101);
        addItem(item);
        advance();
        timer->stop();
        button->setFlag(false);
        sound->setSource(QUrl("qrc:/audio/winmusic.mp3"));
        sound->setLoops(QMediaPlayer::Once);
        sound->play();
        return;
    }
}

void ScenePlay::setState(int state){
    this->state = state;
}
