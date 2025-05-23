#include "otherH/exitText.h"
#include "mainwindow.h"

ExitText::ExitText(QGraphicsItem *parent):Text(parent){
    setName("退出");
}

void ExitText::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    mainWindow->close();
}
