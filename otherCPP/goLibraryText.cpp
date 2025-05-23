#include "otherH/goLibraryText.h"
#include "mainwindow.h"

GoLibraryText::GoLibraryText(QGraphicsItem *parent):Text(parent){
    setName("图鉴");
}

void GoLibraryText::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    QTimer::singleShot(300,mainWindow,[mainWindow](){
        mainWindow->changeScene(MainWindow::LIBRARY);
    });
}
