#ifndef ADVENTUREBUTTON2_H
#define ADVENTUREBUTTON2_H
#include "basicButton.h"

class AdventureButton2 : public BasicButton{
public:
    AdventureButton2();
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;
};

#endif // ADVENTUREBUTTON2_H
