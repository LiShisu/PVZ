#include "mainwindow.h"
#include "otherH/shop.h"
#include "otherH/shovel.h"
#include "otherH/button.h"
#include "otherH/map.h"
#include "otherH/mower.h"
#include "zombieH/basiczombie.h"
#include "zombieH/conezombie.h"
#include "zombieH/bucketzombie.h"
#include "zombieH/flagzombie.h"
#include "zombieH/newspaperzombie.h"
#include "zombieH/screenzombie.h"
#include "zombieH/footballzombie.h"
#include "zombieH/polevaultingzombie.h"
#include <QMediaPlayer>
#include <QAudioOutput>
MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    srand(uint(QTime(0,0,0).secsTo(QTime::currentTime())));// C++ 标准库中的一个函数，用于设置随机数生成器的种子（seed）
    //QTime(0,0,0).secsTo(QTime::currentTime()) 计算从午夜到当前时间的秒数差。
    //uint 是无符号整数类型（unsigned int）。
    //将 secsTo 返回的秒数差转换为 uint 类型，以确保种子是一个无符号整数值。
    sound = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    sound->setAudioOutput(audioOutput);
    sound->setSource(QUrl("qrc:/audio/awooga.mp3"));
    audioOutput->setVolume(1.0);
    timer = new QTimer;
    scene = new QGraphicsScene(this);
    scene->setSceneRect(150, 0, 900, 600);
    scene->setItemIndexMethod(QGraphicsScene::NoIndex);
    Shop *shop = new Shop;
    shop->setPos(520, 45);
    scene->addItem(shop);
    Shovel *shovel = new Shovel;
    shovel->setPos(830, 40);
    scene->addItem(shovel);
    Button *button = new Button(sound, timer);
    button->setPos(970, 20);
    scene->addItem(button);
    Map *map = new Map;
    map->setPos(618, 326);
    scene->addItem(map);
    for (int i = 0; i < 5; ++i)
    {
        Mower *mower = new Mower;
        mower->setPos(210, 130 + 98 * i);
        scene->addItem(mower);
    }
    view = new QGraphicsView(scene, this);
    view->resize(902, 602);
    view->setRenderHint(QPainter::Antialiasing);
    //作用：启用抗锯齿渲染，使绘制的图形边缘更平滑。
    //效果：提高图形的视觉质量，但可能会增加一些计算开销。
    view->setBackgroundBrush(QPixmap(":/images/map0.jpg"));
    view->setCacheMode(QGraphicsView::CacheBackground);
    //作用：启用背景缓存，减少每次绘制时的重绘开销。
    //效果：提高性能，特别是在背景复杂的场景中。
    view->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    //作用：设置视口更新模式为 BoundingRectViewportUpdate，只更新发生变化的区域。
    //效果：减少不必要的重绘，提高性能。
    connect(timer, &QTimer::timeout, scene, &QGraphicsScene::advance);
    //作用：将定时器的 timeout 信号连接到场景的 advance 方法。
    //效果：定时器超时时，场景中的所有项都会调用 advance 方法，更新它们的状态。
    connect(timer, &QTimer::timeout, this, &MainWindow::addZombie);
    connect(timer, &QTimer::timeout, this, &MainWindow::check);
    connect(sound, &QMediaPlayer::positionChanged, this, [&](qint64 position)
            {
                if (position >= sound->duration())
                {
                    // 开场音效播放完毕，开始播放背景音乐
                    sound->setSource(QUrl("qrc:/audio/Mountains.mp3"));
                    sound->setLoops(QMediaPlayer::Infinite); // 设置背景音乐无限循环
                    sound->play();
                }
            });
    /*
    connect(introPlayer, &QMediaPlayer::playbackStateChanged, [&](QMediaPlayer::PlaybackState state)
            {
                if (state == QMediaPlayer::StoppedState)
                {
                    qDebug() << "Intro playback stopped";
                }
            });

    connect(sound, &QMediaPlayer::playbackStateChanged, [&](QMediaPlayer::PlaybackState state)
            {
                if (state == QMediaPlayer::PlayingState)
                {
                    qDebug() << "Background music started";
                }
            });
    */
    sound->play();
    timer->start(33);//间隔33ms
    view->show();
}

MainWindow::~MainWindow()
{
    delete sound;
    delete audioOutput;
    delete timer;
    delete scene;
    delete view;
}

void MainWindow::addZombie()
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
        if (type < 10)
            zombie = new BasicZombie;
        else if (type < 30)
            zombie = new PoleVaultingZombie;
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
        Map* m = qgraphicsitem_cast<Map*>(scene->items(QPointF(618, 326)).at(0));
        m->setPosZ(zombie,pos);
        scene->addItem(zombie);
        update();
    }
}

void MainWindow::check()
{
    static int time = 1 * 1000 / 33;
    static int counter = 0;
    Button* button = qgraphicsitem_cast<Button *>(scene->items(QPointF(970, 20)).at(0));
    if (++counter >= time)
    {
        counter = 0;
        const QList<QGraphicsItem *> items = scene->items();
        foreach (QGraphicsItem *item, items)
            if (item->type() == Zombie::Type && item->x() < 200)
            {
                QPixmap lose(":/images/ZombiesWon.png");
                QGraphicsItem *item = scene->addPixmap(lose);
                item->setPos(336, 92);
                item->setZValue(101);
                scene->advance();
                timer->stop();
                button->setFlag(false);
                sound->setSource(QUrl("qrc:/losemusic.mp3"));
                sound->play();
                return;
            }
    }
}
