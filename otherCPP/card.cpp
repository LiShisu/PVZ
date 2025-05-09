#include "otherH/card.h"
#include "otherH/shop.h"


Card::Card(QString s, int cost, int cool){
    text = s;
    this->cost = cost;
    this->cool = cool;
    counter = 0;
    state = 0;
    //setSelected(false);//	项的当前选中状态	不改变交互能力，仅取消选中状态
    setFlag(QGraphicsItem::ItemIsSelectable, true);
    setAcceptHoverEvents(true);
}

Card::Card(const Card& other){
    QTransform transform;
    transform.scale(0.9, 0.9);
    setTransform(transform);
    text = other.text;
    cost = other.cost;
    cool = other.cool;
    counter = 0;
    state = 2;
    setFlag(QGraphicsItem::ItemIsSelectable, false);//项的可选中能力	禁止用户选中项
}

QRectF Card::boundingRect() const
{
    return QRectF(-45, -30, 100, 60);
}

void Card::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->scale(0.9, 0.8);//如：sx = 0.6：x 轴缩放为原来的 60%;sy = 0.58：y 轴缩放为原来的 58%。
    painter->drawPixmap(QRect(-32, -45, 67, 95), QPixmap(":/images/card_" + text.toLower() +".png"));//card_sunflower
    //painter->drawPixmap(QRect(-35, -42, 70, 70), QPixmap(":/images/" + text + ".png"));
    QFont font;
    font.setPointSizeF(15);
    painter->setFont(font);
    painter->setPen(Qt::NoPen);
    //painter->setPen(*new QColor(0,0,0));
    //painter->drawText(-30, 60, QString().asprintf("%3d", cost[map[text]]));

    if (state == 2) return;

    if (state == 0){
        if (!isSelected()) return;
        QBrush brush(QColor(0, 0, 0, 100));
        painter->setBrush(brush);
        painter->drawRect(QRectF(-32, -45, 67, 95));
        return;
    }//选中卡片

    if (counter < cool)
    {
        QBrush brush(QColor(0, 0, 0, 200));
        painter->setBrush(brush);
        painter->drawRect(QRectF(-32, -45, 67, 92 * (1 - qreal(counter) / cool)));
    }//冷却
    Shop *shop = qgraphicsitem_cast<Shop *>(parentItem());
    if (cost > shop->sun){
        QBrush brush(QColor(0, 0, 0, 100));
        painter->setBrush(brush);
        painter->drawRect(QRectF(-32, -45, 67, 94));
    }//小于阳光数量

}

void Card::advance(int phase)
{
    if (!phase)
        return;
    update();
    if (state != 1 ) return;
    if (counter < cool)
        ++counter;
}

void Card::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    /*
    if (state == 0){
        Shop* shop = qgraphicsitem_cast<Shop*>(scene()->items(QPointF(520, 45)).at(0));
        setSelected(!isSelected());
        event->accept();
        if (isSelected()){
            shop->addCard(*this);
        }else{
            shop->removeCard(text);
        }
        return;
    }
*/
    if (state == 0) { // 选择模式
        Shop* shop = qgraphicsitem_cast<Shop*>(scene()->items(QPointF(300,15)).at(0));//(300, 15)(250,0)
        if (!shop) return;

        // 判断是否已存在同名卡片
        bool alreadyExists = false;
        //if (shop->activeCards.empty()) return;
        QList<Card*> cards = shop->activeCards;
        for (int i =0;i<cards.size();++i) {
            Card* c = cards.at(i);
            if (c->text == this->text) {
                alreadyExists = true;
                break;
            }
        }

        if (!alreadyExists) {
            if (shop->activeCards.size() >= 8) return;//卡槽已满
            shop->addCard(*this); // 添加新卡片
            setSelected(true);
        } else {
            shop->removeCard(text); // 移除已有卡片
            setSelected(false);
        }
        event->accept();
        return;
    }


    Q_UNUSED(event)
    if (state == 2) return;

    else if (state == 1) { // 战斗状态
        if (counter < cool) {
            event->ignore();
            return;
        }

        Shop* shop = qgraphicsitem_cast<Shop*>(parentItem());
        if (shop && shop->sun >= cost) {
            // 允许拖拽种植
            setCursor(Qt::ClosedHandCursor);
            event->accept();
        } else {
            event->ignore();
        }
    }
    /*
    if (counter < cool)
        event->accept();
    //event->accept()：用于标记事件已被处理，阻止事件传播到其他对象。
    //事件传播：未被标记为已处理的事件会继续传播到父组件。
    Shop *shop = qgraphicsitem_cast<Shop *>(parentItem());
     * (1) parentItem()
     * 作用：
     * 返回当前 QGraphicsItem 的父项（QGraphicsItem* 类型）。
     * 父项通常是场景中管理当前项的容器或逻辑上的上级对象。
     * (2) qgraphicsitem_cast<Shop *>(...)
     * 作用：
     * 将 QGraphicsItem* 转换为 Shop* 类型指针。
     * 如果父项是 Shop 类或其子类的实例，转换成功，返回有效指针。
     * 如果父项不是 Shop 类型，返回 nullptr。
     *
    if (cost > shop->sun)
        event->ignore();
    setCursor(Qt::ArrowCursor);
*/
}

void Card::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
    if (state != 1) return;

    if (QLineF(event->screenPos(), event->buttonDownScreenPos(Qt::LeftButton)).length()
            < QApplication::startDragDistance())
        return;
    /*
     *作用：
     *判断鼠标移动距离是否小于系统定义的拖拽阈值（通常为几个像素）。
     *若未达到阈值，直接返回，避免误触拖拽操作。
     *实现原理：
     *event->screenPos()：获取鼠标当前屏幕坐标。
     *event->buttonDownScreenPos(Qt::LeftButton)：获取鼠标左键按下时的屏幕坐标。
     *QLineF(...).length()：计算两点间的欧几里得距离。
     *QApplication::startDragDistance()：返回系统定义的拖拽最小距离（默认值通常为 4-10 像素）。
     */
    QDrag *drag = new QDrag(event->widget());
    //作用：创建一个 QDrag 对象管理拖拽操作。
    //参数：event->widget() 获取触发事件的窗口部件，确保拖拽生命周期与窗口绑定。
    QMimeData *mime = new QMimeData;
    QImage image(":/images/" + text + ".png");
    mime->setText(text);
    //mime->setImageData(image);
    /*
     * 作用：通过 QMimeData 存储拖拽传递的数据，支持文本和图像格式。
     * 关键点：
     * text 应为卡片类型标识符（如字符串 "Peashooter"）。
     * ":/images/..." 是 Qt 资源路径语法，需确保资源文件正确编译到程序中。
     * setImageData 将图像存储为 QVariant，接收方可通过 mimeData->imageData() 获取
     *
     */
    drag->setMimeData(mime);
    drag->setPixmap(QPixmap::fromImage(image));
    drag->setHotSpot(QPoint(35, 35));
    QPixmap emptyCurser(1,1);
    drag->setDragCursor(emptyCurser,Qt::MoveAction);
    /*
     * setPixmap：定义拖拽过程中跟随鼠标的缩略图（通常为卡片的小尺寸图像）。
     * setHotSpot：设置缩略图的热点（即鼠标位置与缩略图的偏移）。
     * 例如 QPoint(35, 35) 表示鼠标位于缩略图中心（假设缩略图尺寸为 70x70）。
     */
    drag->exec();//启动拖拽操作并进入事件循环，返回值为拖拽操作的结果（如 Qt::CopyAction、Qt::IgnoreAction），但此处未处理返回值。
    setCursor(Qt::ArrowCursor);//拖拽结束后将光标恢复为默认箭头（某些场景可能在拖拽中修改光标样式）。
}

void Card::mouseReleaseEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event)
    setCursor(Qt::ArrowCursor);
}

void Card::setState(int state){
    this->state = state;
}

// 在 Card 类中添加悬浮效果
void Card::hoverEnterEvent(QGraphicsSceneHoverEvent* event) {
    if (state == 0) setScale(1.2);
    QGraphicsItem::hoverEnterEvent(event);
    update();
}

void Card::hoverLeaveEvent(QGraphicsSceneHoverEvent* event) {
    setScale(1.0);
    QGraphicsItem::hoverLeaveEvent(event);
    update();
}
