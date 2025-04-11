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
    void setState(int state);

    const static QMap<QString, int> map;
    const static QVector<QString> name;
    const static QVector<int> cost;
    const static QVector<int> cool;
private:
    int state;//0展开，1折叠
    int speed;
};

#endif // PLANTCHOOSE_H
