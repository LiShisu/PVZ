#ifndef GOLIBRARYTEXT_H
#define GOLIBRARYTEXT_H
#include "text.h"

class GoLibraryText : public Text {
public:
    GoLibraryText(QGraphicsItem *parent = nullptr);
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
};

#endif // GOLIBRARYTEXT_H
