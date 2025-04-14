#include "sceneH/chooseScene.h"
#include "otherH/startButton.h"
#include "otherH/plantChoose.h"
#include "otherH/shop.h"

ChooseScene::ChooseScene(QObject *parent) : QGraphicsScene(parent){
    map = new QPixmap(":/images/map0.jpg");
    setBackgroundBrush(QBrush(*map));
    setSceneRect(150, 0, 900, 600);
    setItemIndexMethod(QGraphicsScene::NoIndex);

    PlantChoose *choose = new PlantChoose;
    choose->setPos(150,80);
    addItem(choose);

    StartButton *startButton = new StartButton;
    startButton->setPos(306,547);
    addItem(startButton);

    Shop *shop = new Shop;
    shop->setPos(520, 45);
    addItem(shop);

    sound = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    sound->setAudioOutput(audioOutput);
    sound->setSource(QUrl("qrc:/audio/Faster.mp3"));
    audioOutput->setVolume(1.0);
    sound->play();

    timer = new QTimer;
    timer->start(33);

    connect(timer, &QTimer::timeout, this, &QGraphicsScene::advance);
}

ChooseScene::~ChooseScene(){
    sound->stop();
    timer->stop();
    delete map;
    delete sound;
    delete audioOutput;
    delete timer;

    map = nullptr;
    sound = nullptr;
    audioOutput = nullptr;
    timer = nullptr;
    clear();  // QGraphicsScene::clear() 会删除所有子项
}

void ChooseScene::setMap(QString url){
    delete map;

    map = new QPixmap(url);
    setBackgroundBrush(QBrush(*map));
}
