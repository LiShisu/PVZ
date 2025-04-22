#include "otherH/backButton.h"
#include "mainwindow.h"

BackButton::BackButton(){
    setImage(":/images/Button.png");
    setText("返回开始界面");
    setZValue(101);
    width = 160;
    height = 40;
    setAcceptHoverEvents(true);
}

void BackButton::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    //setImage(":/images/Adventure_0.png");
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    QTimer::singleShot(300,mainWindow,[mainWindow](){
        mainWindow->changeOtherScene(MainWindow::STARTSCENE);
    });
}
