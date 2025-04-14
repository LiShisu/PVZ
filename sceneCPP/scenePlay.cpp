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

<<<<<<< HEAD
ScenePlay::ScenePlay(QObject *parent) : Scene(parent){
    setSound("qrc:/audio/awooga.mp3");
    setMap(":/images/map0.jpg");

    //setItemIndexMethod(QGraphicsScene::NoIndex);
=======
ScenePlay::ScenePlay(QObject *parent) : QGraphicsScene(parent){
    sound = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    sound->setAudioOutput(audioOutput);
    sound->setSource(QUrl("qrc:/audio/awooga.mp3"));
    audioOutput->setVolume(1.0);
    sound->play();

    map = new QPixmap(":/images/map0.jpg");
    setBackgroundBrush(QBrush(*map));

    timer = new QTimer;
    timer->start(33);
    //timer->setInterval(33);//间隔33ms
    setSceneRect(150, 0, 900, 600);
    /*
     * 场景的默认坐标系原点 (0, 0) 位于场景的左上角。通过设置 setSceneRect(150, 0, 900, 600)，实际将场景的“活动区域”偏移到以 (150, 0) 为左上角的范围内。
     * 当关联的 QGraphicsView 未手动设置显示区域时，默认会尝试显示 sceneRect 定义的整个范围。
     * 即使设置了 sceneRect，仍可通过 QGraphicsView::setSceneRect() 让视图显示任意区域。
     *
     * 视图1显示左上角，视图2显示右下角
     * view1->setSceneRect(0, 0, 50, 50);
     * view2->setSceneRect(50, 50, 50, 50);
     *
     * 一个 Scene 可以被多个 View 同时观察，每个 View 可以独立操作（如显示不同区域或缩放级别）。
     *
     * // 将视图中的点转换为场景坐标
     * QPoint viewPos(10, 20);
     * QPointF scenePos = view->mapToScene(viewPos);
     * // 将场景坐标转换为视图坐标
     * QPointF scenePos(100, 150);
     * QPoint viewPos = view->mapFromScene(scenePos).toPoint();
     *
     * 坐标类型	   参考系            影响变换           应用场景
     * 场景坐标	场景原点 (0,0)	不受视图变换影响	  全局定位、逻辑计算
     * 视图坐标	视图窗口左上角	   受视图缩放、滚动影响	  用户交互事件处理（如鼠标点击）
     */

    setItemIndexMethod(QGraphicsScene::NoIndex);
>>>>>>> 7bb9e46c9c5ed95b098322a25fe304c1fe715eeb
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
    //connect(timer, &QTimer::timeout, this, &ScenePlay::addZombie);
    //connect(timer, &QTimer::timeout, this, &ScenePlay::checkLose);
    connect(sound, &QMediaPlayer::positionChanged, this, [&](qint64 position)
            {
                if (position >= sound->duration())
                {
                    // 开场音效播放完毕，开始播放背景音乐
                    sound->setSource(QUrl("qrc:/audio/Faster.mp3"));
                    sound->setLoops(QMediaPlayer::Infinite); // 设置背景音乐无限循环
                    sound->play();
                }
            });
}

<<<<<<< HEAD
=======
ScenePlay::~ScenePlay(){
    sound->stop();
    delete sound;
    delete audioOutput;
    delete timer;
    delete map;

    sound = nullptr;
    audioOutput = nullptr;
    timer = nullptr;
    map = nullptr;

    clear();  // QGraphicsScene::clear() 会删除所有子项
}

>>>>>>> 7bb9e46c9c5ed95b098322a25fe304c1fe715eeb
void ScenePlay::addZombie()
{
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
        else if (type < 70)
            zombie = new ConeZombie;
        else if (type < 80)
            zombie = new BucketZombie;
        else if (type < 90)
            zombie = new ScreenZombie;
        else
            zombie = new FootballZombie;
        QPointF pos(1028, 130 + 98 * i);
        zombie->setPos(pos);
        Map* m = qgraphicsitem_cast<Map*>(items(QPointF(618, 326)).at(0));
        m->setPosZ(zombie,pos);
        addItem(zombie);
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
                advance();
                timer->stop();
                button->setFlag(false);
                sound->setSource(QUrl("qrc:/losemusic.mp3"));
                sound->play();
                return;
            }
    }
}
<<<<<<< HEAD
=======

void ScenePlay::setMap(QString url){

    //if (map != nullptr)
        delete map;
    map = new QPixmap(url);
    setBackgroundBrush(QBrush(*map));
}
>>>>>>> 7bb9e46c9c5ed95b098322a25fe304c1fe715eeb
