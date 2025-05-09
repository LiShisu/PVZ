#ifndef BACKBUTTON_H
#define BACKBUTTON_H

#include "basicButton.h"
#include "mainwindow.h"

class BackButton : public BasicButton{
public:
    BackButton(MainWindow::SceneType type);//type是MainWindow的枚举
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    MainWindow::SceneType type;
};

#endif // BACKBUTTON_H
