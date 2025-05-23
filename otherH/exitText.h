#ifndef EXITTEXT_H
#define EXITTEXT_H
#include "text.h"

class ExitText : public Text {
public:
    ExitText(QGraphicsItem *parent = nullptr);
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif // EXITTEXT_H
