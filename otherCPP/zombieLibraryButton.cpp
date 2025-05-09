#include "otherH/zombieLibraryButton.h"
#include "mainwindow.h"

ZombieLibraryButton::ZombieLibraryButton(){
    setImage(":/images/zombie.png");
    setText("僵尸图鉴");
    setZValue(101);
    width = 300;
    height = 300;
    //setAcceptHoverEvents(true);
}

void ZombieLibraryButton::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    QTimer::singleShot(300,mainWindow,[mainWindow](){
        mainWindow->changeScene(MainWindow::ZOMBIELIBRARY);
    });
}
