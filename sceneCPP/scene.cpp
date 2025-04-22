#include "sceneH/scene.h"

Scene::Scene(QObject *parent) : QGraphicsScene(parent){
    sound = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    sound->setAudioOutput(audioOutput);
    audioOutput->setVolume(1.0);
    map=nullptr;
    timer = new QTimer;
    timer->start(33);
    setItemIndexMethod(QGraphicsScene::NoIndex);
}

Scene::~Scene(){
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

void Scene::setMap(QString url){

    //if (map != nullptr)
    delete map;
    map = new QPixmap(url);
    setBackgroundBrush(*map);
}

void Scene::setSound(QString url){
    if (sound->isPlaying())
        sound->stop();
    sound->setSource(QUrl(url));
    sound->play();
    sound->setLoops(QMediaPlayer::Infinite);
}
