#include "../plantH/chomper.h"
Chomper::Chomper()
{
    atk = 1800;
    hp = 300;
    time=int(4 * 1000 / 33);//33毫秒一帧
    setMovie(":/images/Chomper.gif");
    QMovie *movie=new QMovie(":/images/Chomper.gif");
    if(movie)
    {
        //scaledSize函数可用于获取或设置动画播放时尺寸，能在初始化对gif图片进行放大缩小
        QSize originalSize=movie->scaledSize();
        QSize scaledSize=originalSize*1.5;
        movie->setScaledSize(scaledSize);
    }

}

void Chomper::advance(int phase)
{
    if (!phase)
        return;
    update();
    if (hp <= 0)
    {
        scene()->removeItem(this);
        delete this;
    }
    else if (state == 0)
    {
        QList<QGraphicsItem *> items = collidingItems();
        if(!items.isEmpty())
        {
            foreach (QGraphicsItem *item, items)
            {
                if(item->type()==Zombie::Type)
                {
                    state=1;
                    setMovie(":/images/ChomperAttack.gif");
                    //获取僵尸对象并将其从场景中移除
                    Zombie*zombie=qgraphicsitem_cast<Zombie*>(item);
                    if(zombie)
                    {
                        QGraphicsScene*scence=this->scene();
                        scence->removeItem(zombie);
                        delete zombie;
                    }
                    break;
                }
            }
        }
    }
    //切换咀嚼动画
    else if (state == 1 && movie->currentFrameNumber() == movie->frameCount() - 1)
    {
        setMovie(":/images/ChomperDigest.gif");
    }
    else if(++counter>=time)
    {
        counter=0;
        state=0;
        setMovie(":/images/Chomper.gif");
    }
}

bool Chomper::collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const
{
    Q_UNUSED(mode)
    return other->type() == Zombie::Type && pos().y()==other->pos().y()&&qAbs(pos().x()-other->pos().x())< 100;//计算僵尸与植物之间的线段长度绝对值
}
