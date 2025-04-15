#ifndef ZOMBIE_H
#define ZOMBIE_H

#include <QGraphicsScene>
#include <QGraphicsItem>
#include <QPainter>
#include <QPainterPath>
#include <QMovie>
#include <QTimer>

class Zombie : public QGraphicsItem
{
public:
    int hp;//血量
    int atk;//攻击
    int state;//状态（0行走/1攻击/2死亡)
    qreal speed;//qreal类似double
    enum { Type = UserType + 2};
    //为自定义的图形项分配唯一的类型标识符，以便在场景中识别不同类型的图形项
    //植物为1，僵尸为2,其它为3
    Zombie();
    virtual ~Zombie() override;
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    bool collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const override;
    int type() const override;
    void setMovie(QString path);
    void setHead(QString path);
    void startHighlight();
protected:
    QMovie *movie;
    QMovie *head;
private:
    bool isHighlighted = false;
    QTimer highlightTimer;
    //QPainterPath getOutlinePath(const QImage& img) const;
};

#endif // ZOOMBIE_H
