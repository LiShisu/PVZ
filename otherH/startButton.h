#ifndef STARTBUTTON_H
#define STARTBUTTON_H
#include "basicButton.h"

class StartButton : public BasicButton{
public:
    StartButton();
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif // STARTBUTTON_H
