#ifndef TEXT_H
#define TEXT_H
#include <QGraphicsSimpleTextItem>
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsSceneHoverEvent>

class Text : public QGraphicsSimpleTextItem{
public:
    Text(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    //void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void hoverEnterEvent(QGraphicsSceneHoverEvent* event) override;
    void hoverLeaveEvent(QGraphicsSceneHoverEvent* event) override;

    void setName(QString name);
};

#endif // TEXT_H
