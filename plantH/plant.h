#ifndef PLANT_H
#define PLANT_H

#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QPainter>
#include <QMovie>
#include "../otherH/pea.h"
#include "../zombieH/zombie.h"

class Plant : public QGraphicsItem
{
public:
    int hp;//血量
    int state;//状态
    enum { Type = UserType + 1};//植物为1，僵尸为2，其它为3
    Plant();
    virtual ~Plant() override;
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    bool collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const override;
    int type() const override;
    void setMovie(QString path);
    virtual void setDaytime(int daytime);
protected:
    QMovie *movie;
    int atk;//攻击
    int counter;//控制技能释放时间间隔
    int time;//技能冷却时间
    int daytime;//0白天，1黑夜
};

#endif // PLANT_H
