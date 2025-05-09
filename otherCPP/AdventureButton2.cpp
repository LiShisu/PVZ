#include "otherH/AdventureButton2.h"
#include "mainwindow.h"

AdventureButton2::AdventureButton2(){
    setImage(":/images/Adventure_1.png");
    setZValue(101);
    width = 350;
    height = 130;
    setAcceptHoverEvents(true);
}

void AdventureButton2::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    QTimer::singleShot(300,mainWindow,[mainWindow](){
        mainWindow->changeScene(MainWindow::DARKGAME);
    });
    update();
}

void AdventureButton2:: hoverEnterEvent(QGraphicsSceneHoverEvent* event){
    setImage(":/images/Adventure_0.png");
    QGraphicsItem::hoverEnterEvent(event);
    update();
}

void AdventureButton2::hoverLeaveEvent(QGraphicsSceneHoverEvent* event) {
    setImage(":/images/Adventure_1.png");
    QGraphicsItem::hoverLeaveEvent(event);
    update();
}
