#include "../otherH/card.h"
#include "../otherH/shop.h"

const QMap<QString, int> Card::map = {{"SunFlower", 0}, {"Peashooter", 1}, {"CherryBomb", 2}, {"WallNut", 3},
                                      {"SnowPea", 4}, {"PotatoMine", 5}, {"Repeater", 6}};
const QVector<QString> Card::name = {"SunFlower", "Peashooter", "CherryBomb", "WallNut",
                                     "SnowPea", "PotatoMine", "Repeater"};
const QVector<int> Card::cost = {50, 100, 150, 50, 175, 25, 200};
const QVector<int> Card::cool = {227, 227, 606, 606, 227, 606, 227};

Card::Card(QString s)
{
    text = s;
    counter = 0;
}

QRectF Card::boundingRect() const
{
    return QRectF(-50, -30, 100, 60);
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
    if (counter < cool[map[text]])
    {
        QBrush brush(QColor(0, 0, 0, 200));
        painter->setBrush(brush);
        painter->drawRect(QRectF(-32, -45, 67, 92 * (1 - qreal(counter) / cool[map[text]])));
    }
    Shop *shop = qgraphicsitem_cast<Shop *>(parentItem());
    if (cost[map[text]] > shop->sun){
        QBrush brush(QColor(0, 0, 0, 100));
        painter->setBrush(brush);
        painter->drawRect(QRectF(-32, -45, 67, 92));
    }

}

void Card::advance(int phase)
{
    if (!phase)
        return;
    update();
    if (counter < cool[map[text]])
        ++counter;
}

void Card::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    Q_UNUSED(event)
    if (counter < cool[map[text]])
        event->accept();
    Shop *shop = qgraphicsitem_cast<Shop *>(parentItem());
    /*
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
     */
    if (cost[map[text]] > shop->sun)
        event->ignore();
    setCursor(Qt::ArrowCursor);
}

void Card::mouseMoveEvent(QGraphicsSceneMouseEvent *event)
{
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
