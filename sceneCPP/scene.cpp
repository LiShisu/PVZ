#include "sceneH/scene.h"
#include <QDebug>
#include <QGraphicsSceneMouseEvent>

Scene::Scene(QObject *parent) : QGraphicsScene(parent){
    sound = new QMediaPlayer;
    audioOutput = new QAudioOutput;
    sound->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.8);
    map = nullptr;

    setItemIndexMethod(QGraphicsScene::NoIndex);

    setSceneRect(0, 0, 900, 600);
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
}

Scene::~Scene(){
    sound->stop();
    delete sound;
    delete audioOutput;
    delete map;

    sound = nullptr;
    audioOutput = nullptr;
    map = nullptr;

    clear();  // QGraphicsScene::clear() 会删除所有子项
}

void Scene::setMap(QString url){

    //if (map != nullptr)
    delete map;
    map = new QPixmap(":/images/"+url);
    if (url == "map0.jpg" || url == "map1.jpg")
        setBackgroundBrush(*map);
    else
        setBackgroundBrush(map->scaled(900, 600, Qt::IgnoreAspectRatio));

}

void Scene::setSound(QString url){
    if (sound->isPlaying())
        sound->stop();
    sound->setSource(QUrl("qrc:/audio/"+url+".mp3"));
    //sound->play();
    sound->setLoops(QMediaPlayer::Infinite);
    sound->play();
}

/*
void Scene::mousePressEvent(QGraphicsSceneMouseEvent *event) {
    event->ignore();
    qDebug()<< event->scenePos();
}
*/
