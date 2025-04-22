#include "mainwindow.h"
#include "sceneH/scenePlay.h"
#include "sceneH/startScene.h"
#include "sceneH/library.h"
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTime>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    srand(uint(QTime(0,0,0).secsTo(QTime::currentTime())));// C++ 标准库中的一个函数，用于设置随机数生成器的种子（seed）
    //QTime(0,0,0).secsTo(QTime::currentTime()) 计算从午夜到当前时间的秒数差。
    //uint 是无符号整数类型（unsigned int）。
    //将 secsTo 返回的秒数差转换为 uint 类型，以确保种子是一个无符号整数值。

    scene = new StartScene(this);

    view = new QGraphicsView(scene, this);
    view->resize(902, 602);
    view->setRenderHint(QPainter::Antialiasing);
    //作用：启用抗锯齿渲染，使绘制的图形边缘更平滑。
    //效果：提高图形的视觉质量，但可能会增加一些计算开销。
    view->setCacheMode(QGraphicsView::CacheBackground);
    //作用：启用背景缓存，减少每次绘制时的重绘开销。
    //效果：提高性能，特别是在背景复杂的场景中。
    view->setViewportUpdateMode(QGraphicsView::BoundingRectViewportUpdate);
    //作用：设置视口更新模式为 BoundingRectViewportUpdate，只更新发生变化的区域。
    //效果：减少不必要的重绘，提高性能。

    view->show();
}

MainWindow::~MainWindow()
{
    delete scene;
    delete view;
    view = nullptr;
    scene = nullptr;
}

void MainWindow::changeScene(QString map){
    qDebug() << "Scene changed";
    QGraphicsScene *oldScene = nullptr;
    if (view->scene())
        oldScene = view->scene();
    scene = new ScenePlay(map,this);
    view->setScene(scene);
    if (oldScene)
        oldScene->deleteLater();
}

void MainWindow::changeOtherScene(int sceneStyle){
    qDebug() << "Scene changed Library";
    QGraphicsScene *oldScene = nullptr;
    if (view->scene())
        oldScene = view->scene();

    switch (sceneStyle) {
    case LIBRARY:
        scene = new Library(this);
        break;
    case STARTSCENE:
        scene = new StartScene(this);
        break;
    default:
        break;
    }

    view->setScene(scene);
    if (oldScene)
        oldScene->deleteLater();
}
