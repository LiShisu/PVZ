#include "otherH/AdventureButton.h"
#include "mainwindow.h"

AdventureButton::AdventureButton(){
    setImage(":/images/Adventure_1.png");
    setZValue(101);
    width = 350;
    height = 130;
    setAcceptHoverEvents(true);
}

void AdventureButton::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    setImage(":/images/Adventure_0.png");
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    QTimer::singleShot(300,[mainWindow](){
        mainWindow->changeScene("map0");
    });
    update();
}

void AdventureButton:: hoverEnterEvent(QGraphicsSceneHoverEvent* event){
    setImage(":/images/Adventure_0.png");
    QGraphicsItem::hoverEnterEvent(event);
    update();
}

void AdventureButton::hoverLeaveEvent(QGraphicsSceneHoverEvent* event) {
    setImage(":/images/Adventure_1.png");
    QGraphicsItem::hoverLeaveEvent(event);
    update();
}
