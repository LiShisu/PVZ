#ifndef BACKBUTTON_H
#define BACKBUTTON_H

#include "basicButton.h"

class BackButton : public BasicButton{
public:
    BackButton();
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif // BACKBUTTON_H
