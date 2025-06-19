#include "../zombieH/zombie.h"
#include "../plantH/plant.h"
#include <QDebug>

Zombie::Zombie()
{
    movie = head = nullptr;
    hp = atk = state = 0;
    speed = 0.0;
}

Zombie::~Zombie()
{
    delete movie;
    delete head;

    movie = nullptr;
    head = nullptr;
}

QRectF Zombie::boundingRect() const
{
    return QRectF(-80, -100, 200, 140);
}
void Zombie::startHighlight()
{
    isHighlighted = true;
    highlightTimer.singleShot(150, [this](){
        isHighlighted = false;
        //update();
    });
    update();
}
void Zombie::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)//告诉编译器忽略未使用的参数（避免警告）
    Q_UNUSED(widget)
    QImage image = movie->currentImage();

    if(isHighlighted) {
        const int w = image.width();
        const int h = image.height();
        for(int i = 0; i < h; ++i) {
            uchar *line = image.scanLine(i);
            for(int j = 5; j < w -5; ++j) {
                const int offset = j << 2; // BGRA格式
                // 调整颜色通道（黄白色）
                line[offset + 2] = qMin(255, line[offset + 2] + 80); // 增强红色
                line[offset + 1] = qMin(255, line[offset + 1] + 60); // 增强绿色
                line[offset]     = qMax(0,   line[offset] - 40);     // 减弱蓝色
            }
        }
    }
    if (speed < 0.55 && state != 3)
    {
        if (state != 2)
            movie->setSpeed(50);
        int w = image.width();
        int h = image.height();
        for (int i = 0; i < h; ++i)
        {
            uchar *line = image.scanLine(i);//取行像素，一行为一个line数组
            for (int j = 5; j < w - 5; ++j)//跳过图像左右两侧各 5 个像素，只处理中间的像素。
                line[j << 2] = 200;
            //每四个索引为一个像素，共占用四个字节，存储信息分别为红色、绿色、蓝色、透明度（RGBA），图像格式为QImage::Format_RGBA8888
            //但这里图像格式为QImage::Format_RGB32，存储顺序为BGRA
            //此处j<<2是位运算，相当于j*4，到达的索引是第5个像素（从0计数）的第一个索引，即“蓝色”处，且修改对应的值为200，
            //让图像偏蓝（参考颜色取值为0~255）
            //若要设置图像格式，可以QImage image(width, height, QImage::Format_RGBA8888);
        }
    }
    painter->drawImage(QRectF(-70, -100, 140, 140), image);
    if (head)
    {
        image = head->currentImage();
        if (speed < 0.55)
        {
            int w = image.width();
            int h = image.height();
            for (int i = 0; i < h; ++i)
            {
                uchar *line = image.scanLine(i);
                for (int j = 5; j < w - 5; ++j)
                    line[j << 2] = 200;
            }
        }
        painter->drawImage(QRectF(0, -100, 140, 140), image);
    }
}
bool Zombie::collidesWithItem(const QGraphicsItem *other, Qt::ItemSelectionMode mode) const
{
    Q_UNUSED(mode)
    return other->type() == Plant::Type && qFuzzyCompare(other->y(), y()) && qAbs(other->x() - x()) < 30;
}
/* other->type() == Plant::Type && qFuzzyCompare(other->y(), y()) && qAbs(other->x() - x()) < 30;是否碰撞
 * other->type() == Plant::Type碰撞对象是否为植物？
 * qFuzzyCompare(other->y(), y())————Y轴判断y坐标是否相同
 * qAbs(other->x() - x()) < 30————X轴判断x坐标距离小于30
 */

int Zombie::type() const
{
    return Type;
}

//更新动画
void Zombie::setMovie(QString path)
{
    if (movie)
        delete movie;
    movie = new QMovie(path);
    movie->start();
}

void Zombie::setHead(QString path)
{
    if (head)
        delete head;
    head = new QMovie(path);
    head->start();
}
