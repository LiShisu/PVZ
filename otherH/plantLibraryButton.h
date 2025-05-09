#ifndef PLANTLIBRARYBUTTON_H
#define PLANTLIBRARYBUTTON_H
#include "basicButton.h"

class PlantLibraryButton : public BasicButton{
public:
    PlantLibraryButton();
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif // PLANTLIBRARYBUTTON_H
