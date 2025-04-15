#ifndef SCENEPLAY_H
#define SCENEPLAY_H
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
    void setState(int state);

private:
    int state;//0选择植物;1开始游戏
};

#endif // SCENEPLAY_H
