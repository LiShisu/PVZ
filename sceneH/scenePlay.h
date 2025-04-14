#ifndef SCENEPLAY_H
#define SCENEPLAY_H
<<<<<<< HEAD
#include "scene.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>

class ScenePlay : public Scene{
    Q_OBJECT  // 必须包含 Q_OBJECT 宏（若需要信号槽）
public:
    ScenePlay(QObject *parent = nullptr);
    //~ScenePlay() override;
    void addZombie();
    void checkLose();

    /*
=======
#include <QGraphicsScene>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>
#include "otherH/shop.h"

class ScenePlay : public QGraphicsScene{
    Q_OBJECT  // 必须包含 Q_OBJECT 宏（若需要信号槽）
public:
    ScenePlay(QObject *parent = nullptr);
    ~ScenePlay() override;
    void setMap(QString url);
    void addZombie();
    void checkLose();

>>>>>>> 7bb9e46c9c5ed95b098322a25fe304c1fe715eeb
private:
    QPixmap *map;
    QMediaPlayer *sound;
    QAudioOutput *audioOutput;
    QTimer *timer;
<<<<<<< HEAD
    */
=======
    Shop *shop;
>>>>>>> 7bb9e46c9c5ed95b098322a25fe304c1fe715eeb
};

#endif // SCENEPLAY_H
