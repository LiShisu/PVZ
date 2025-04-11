#ifndef SCENEPLAY_H
#define SCENEPLAY_H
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

private:
    QPixmap *map;
    QMediaPlayer *sound;
    QAudioOutput *audioOutput;
    QTimer *timer;
    Shop *shop;
};

#endif // SCENEPLAY_H
