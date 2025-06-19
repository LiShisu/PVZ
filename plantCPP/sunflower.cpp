#include "../plantH/sunflower.h"
#include <QDebug>
#include "../otherH/sun.h"
#include "otherH/shovel.h"

SunFlower::SunFlower()
{
    hp = 300;
    state = 0;
    time = int(10.0 * 1000 / 33);
    setMovie(":/images/SunFlower.gif");
    setAcceptDrops(true);//打开拖放事件
}

void SunFlower::advance(int phase)
{
    if (!phase)
        return;
    update();
    if (hp <= 0)//如果向日葵的生命值为 0，则删除它。
        delete this;
    else if (++counter >= time)// 如果计数器超过时间间隔
    {
        counter = 0;// 重置计数器
        scene()->addItem(new Sun(pos()));// 在当前位置生成一个阳光
    }
}

/*
 * scene() 是一个方法，通常属于 QGraphicsItem 或其子类（比如 QGraphicsPixmapItem 或自定义的图形项类）,
 * 它的作用是返回当前图形项所在的 QGraphicsScene 对象。
 * QGraphicsScene 是 Qt 中用于管理图形项（QGraphicsItem）的容器。它就像是一个画布，所有图形项都在这个画布上绘制。
 * QGraphicsItem 是所有图形项的基类，表示场景中的一个可绘制对象。
 * SunFlower 可能是一个继承自 QGraphicsItem 的类，因此它可以通过 scene() 方法获取它所在的场景。
 */

void  SunFlower::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option);
    Q_UNUSED(widget);
    QImage image = movie->currentImage();

    //QPen borderPen(Qt::red, 2);  //宽度为 2
    //painter->setPen(borderPen);

    int w = image.width();
    int h = image.height();
    if (state == 1){
        for (int i = 0; i < h; ++i)
        {
            uchar *line = image.scanLine(i);//取行像素，一行为一个line数组
            for (int j = 5; j < w - 5; ++j)//跳过图像左右两侧各 5 个像素，只处理中间的像素。
                line[j*4 +1] = 200;
                //每四个索引为一个像素，共占用四个字节，存储信息分别为红色、绿色、蓝色、透明度（RGBA），图像格式为QImage::Format_RGBA8888
                //但这里图像格式为QImage::Format_RGB32，存储顺序为BGRA
                //此处j<<2是位运算，相当于j*4，到达的索引是第5个像素（从0计数）的第一个索引，即“蓝色”处，且修改对应的值为200，
                //让图像偏蓝（参考颜色取值为0~255）
                //若要设置图像格式，可以QImage image(width, height, QImage::Format_RGBA8888);
        }
    }
    painter->drawImage(boundingRect(), image);
    //painter->drawRect(boundingRect());
}

void SunFlower::dragEnterEvent(QGraphicsSceneDragDropEvent *event)
{
    if (event->mimeData()->text() == "Shovel")
    {
        state = 1;
        time = time/5;
        update();// 触发界面重绘（用于视觉反馈）
        event->accept();//允许事件继续传递
    }
     //event->mimeData()：
     //获取拖放操作中携带的数据，数据以 MIME 类型（如文本、图像、URL 等）封装。
     //hasText()：
     //判断拖动的数据是否包含文本（例如纯文本、富文本或 URL）。
    else event->ignore();
    //setAccepted(false)：
    // 拒绝拖放操作，拖动图标会显示“禁止”符号（🚫），用户无法在此区域释放数据。
}

void SunFlower::dragLeaveEvent(QGraphicsSceneDragDropEvent *event)
{
    state = 0;
    time = time*5;
    update();
    //qDebug() << "leave";
    event->ignore();
}

//dragdrop事件是配套一体的，只有enter accept了，leave和drop才能触发

void SunFlower::dropEvent(QGraphicsSceneDragDropEvent *event){
    if (event->mimeData()->text() == "Shovel")
    {
        QPointF pos = mapToScene(event->pos());
        pos.setX((int(pos.x()) - 249) / 82 * 82 + 290);
        pos.setY((int(pos.y()) - 81) / 98 * 98 + 130);
        //目的：将释放位置对齐到游戏地图的 种植网格（类似植物大战僵尸的格子）。
        //计算逻辑（以 X 坐标为例）：
        //int(pos.x()) - 249：减去网格起始偏移量（249 是第一个格子的左边界）。
        //-/ 82：计算横向格子索引（每个格子宽 82 像素）。
        // * 82 + 290：重新对齐到格子中心（290 是修正后的起始位置）。
        // Y 坐标同理：纵向格子高度为 98 像素，起始偏移量为 81，修正后为 130。

        Shovel *shovel = qgraphicsitem_cast<Shovel *>(scene()->items(QPointF(830, 15))[0]);
        shovel->removePlant(pos);
        event->accept();
        //update();
    }else event->ignore();
}

void SunFlower::setDaytime(int d){
    daytime=d;
    if (d==0){
        time = int(10.0 * 1000 / 33);//技能冷却时间
    }
    else{
        time = int(20.0 * 1000 / 33);
        //qDebug() << "black";
    }
}
