#include "../plantH/plant.h"
#include "../zombieH/zombie.h"

Plant::Plant()
{
    movie = nullptr;
    atk = counter = state = time = daytime = 0;
}

Plant::~Plant()
{
    delete movie;
    movie = nullptr;
}

QRectF Plant::boundingRect() const
{
    return QRectF(-35, -35, 70, 70);
}

void Plant::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawImage(boundingRect(), movie->currentImage());
    /*
     *  工作原理
     *  加载动画：
     *  使用 QMovie 加载动画（如 GIF 文件）。
     *  QMovie 会自动播放动画，并在每一帧更新时提供当前帧的图像。
     *  绘制当前帧：
     *  在 paint 方法中，使用 QPainter 的 drawImage 方法将当前帧的图像绘制到图形项的边界矩形中。
     *  更新动画：
     *  每当动画更新到下一帧时，QMovie 会通过信号通知图形项重新绘制（调用 update() 方法）。
     *  图形项会再次调用 paint 方法，绘制新的帧图像。
     */
}

bool Plant::collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const
{
    Q_UNUSED(mode)
    return other->type() == Zombie::Type && qFuzzyCompare(other->y(), y()) && qAbs(x()- other->x() < 40);
}

int Plant::type() const
{
    return Type;
}

void Plant::setMovie(QString path)
{
    if (movie)
        delete movie;
    movie = new QMovie(path);
    movie->start();
}

void Plant::setDaytime(int daytime){
    this->daytime = daytime;
}
