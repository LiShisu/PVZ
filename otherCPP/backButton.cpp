#include "otherH/backButton.h"
#include "mainwindow.h"

BackButton::BackButton(MainWindow::SceneType type){
    this->type = type;
    setImage(":/images/Button.png");

    switch (type) {
    case MainWindow::STARTSCENE:
        setText("返回开始界面");
        break;
    case MainWindow::LIBRARY:
        setText("返回图鉴选择");
        break;
    default:
        break;
    }
    setZValue(101);
    width = 160;
    height = 40;
    //setAcceptHoverEvents(true);
}

void BackButton::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    mainWindow->changeScene(type);
}
