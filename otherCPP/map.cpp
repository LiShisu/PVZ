#include "../otherH/map.h"

Map::Map()
{
    dragOver = false;
    setAcceptDrops(true);//打开拖放事件
    setZValue(0);
}

QRectF Map::boundingRect() const
{
    return QRectF(-369, -235, 738, 470);
}

void Map::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(painter)
    Q_UNUSED(option)
    Q_UNUSED(widget)
    // painter->setPen(Qt::black);
    // painter->drawRect(boundingRect());
}

void Map::dragEnterEvent(QGraphicsSceneDragDropEvent *event)
{
    if (event->mimeData()->hasText())
    {
        event->accept();// 拦截当此event向更高组件传递
        dragOver = true;// 标记当前处于拖放悬停状态
        //update();// 触发界面重绘（用于视觉反馈）
    }
    /*
     *event->mimeData()：
     *获取拖放操作中携带的数据，数据以 MIME 类型（如文本、图像、URL 等）封装。
     *hasText()：
     *判断拖动的数据是否包含文本（例如纯文本、富文本或 URL）。
     */
    else
        event->ignore();
    //setAccepted(false)：
    // 拒绝拖放操作，拖动图标会显示“禁止”符号（🚫），用户无法在此区域释放数据。
}

void Map::dragLeaveEvent(QGraphicsSceneDragDropEvent *event)
{
    //event->ignore();
    Q_UNUSED(event);
    dragOver = false;
    update();
}

void Map::dropEvent(QGraphicsSceneDragDropEvent *event)
{
    dragOver = false;
    if (event->mimeData()->hasText())
    {
        QString s = event->mimeData()->text();
        QPointF pos = mapToScene(event->pos());
        pos.setX((int(pos.x()) - 249) / 82 * 82 + 290);
        pos.setY((int(pos.y()) - 81) / 98 * 98 + 130);
        /*目的：将释放位置对齐到游戏地图的 种植网格（类似植物大战僵尸的格子）。
         * 计算逻辑（以 X 坐标为例）：
         * int(pos.x()) - 249：减去网格起始偏移量（249 是第一个格子的左边界）。
         * / 82：计算横向格子索引（每个格子宽 82 像素）。
         * * 82 + 290：重新对齐到格子中心（290 是修正后的起始位置）。
         * Y 坐标同理：纵向格子高度为 98 像素，起始偏移量为 81，修正后为 130。
        */
        if (s == "Shovel")
        {
            Shovel *shovel = qgraphicsitem_cast<Shovel *>(scene()->items(QPointF(830, 15))[0]);
            shovel->removePlant(pos);
        }
        else
        {
            Shop *shop = qgraphicsitem_cast<Shop *>(scene()->items(QPointF(300, 15))[0]);
            shop->addPlant(s, pos);
        }
    }
    update();
}

void Map::setPosZ(QGraphicsItem* item ,QPointF pos){
    if (item->type()==Zombie::Type){
        switch (qRound(pos.y())) {
        case ONE:item->setZValue(2);break;
        case TWO:item->setZValue(4);break;
        case THREE:item->setZValue(6);break;
        case FOUR:item->setZValue(8);break;
        case FIVE:item->setZValue(10);break;

        default:break;}
    }else if (item->type()==Plant::Type) {
        switch (qRound(pos.y())) {
        case ONE:item->setZValue(1);break;
        case TWO:item->setZValue(3);break;
        case THREE:item->setZValue(5);break;
        case FOUR:item->setZValue(7);break;
        case FIVE:item->setZValue(9);break;

        default:break;}

    }
}
