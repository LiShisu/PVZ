#ifndef PLANTCHOOSE_H
#define PLANTCHOOSE_H
#include "other.h"

class PlantChoose : public Other
{
public:
    PlantChoose();
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    void advance(int phase) override;
    void addShopCard();

    const static QMap<QString, int> map;
    const static QVector<QString> name;
    const static QVector<int> cost;
    const static QVector<int> cool;
private:
    int speed;
};

#endif // PLANTCHOOSE_H
