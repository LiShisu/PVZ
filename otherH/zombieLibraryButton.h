#ifndef ZOMBIELIBRARYBUTTON_H
#define ZOMBIELIBRARYBUTTON_H
#include "basicButton.h"

class ZombieLibraryButton : public BasicButton{
public:
    ZombieLibraryButton();
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
};
#endif // ZOMBIELIBRARYBUTTON_H
