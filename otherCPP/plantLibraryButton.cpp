#include "otherH/plantLibraryButton.h"
#include "mainwindow.h"

PlantLibraryButton::PlantLibraryButton(){
    setImage(":/images/SunFlower.png");
    setText("植物图鉴");
    setZValue(101);
    width = 200;
    height = 200;
    //setAcceptHoverEvents(true);
}

void PlantLibraryButton::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    QTimer::singleShot(300,mainWindow,[mainWindow](){
        mainWindow->changeScene(MainWindow::PLANTLIBRARY);
    });
}
