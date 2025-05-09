#ifndef SCENEPLAY_H
#define SCENEPLAY_H
#include "scene.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>

class ScenePlay : public Scene{
    Q_OBJECT  // 必须包含 Q_OBJECT 宏（若需要信号槽）
public:
    ScenePlay(QString map, QObject *parent = nullptr);
    ~ScenePlay();
    //~ScenePlay() override;
    void start() override;
    void end() override;
    void addZombie();
    void checkLose();
    void checkWin();
    void setState(int state);
    //bool getDaytime();//true白天；false黑夜
    bool daytime;//true白天；false黑夜

private:
    int state;//0选择植物;1开始游戏
    int countDown;//胜利倒计时
    QTimer *timer;
    int zombieNum;
};

#endif // SCENEPLAY_H
