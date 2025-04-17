#ifndef ADVENTUREBUTTON_H
#define ADVENTUREBUTTON_H
#include "basicButton.h"

class AdventureButton : public BasicButton{
public:
    AdventureButton();
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;
};

#endif // ADVENTUREBUTTON_H
