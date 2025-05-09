#include "otherH/button.h"
#include "otherH/optionsMenuback.h"

Button::Button(QMediaPlayer *s, QTimer *t)
{
    sound = s;
    timer = t;
    flag = false;
}

Button::Button(const Button& other){
    sound = other.sound;
    timer = other.timer;
    flag = true;
}

QRectF Button::boundingRect() const
{
    return QRectF(-80, -20, 160, 40);
}

void Button::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawPixmap(QRect(-80, -20, 160, 40), QPixmap(":/images/Button.png"));
    painter->setPen(Qt::green);
    int fontId = QFontDatabase::addApplicationFont(":/fonts/PublicPixel.otf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (fontFamilies.isEmpty()) qDebug()<<"0000";
    QString fontFamily = fontFamilies.at(0);
    QFont font(fontFamily, 14, QFont::Bold, true);
    painter->setFont(font);
    if (timer->isActive())
        painter->drawText(boundingRect(), Qt::AlignCenter, "pause");
    else
        painter->drawText(boundingRect(), Qt::AlignCenter, "continue");
}

void Button::mousePressEvent(QGraphicsSceneMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)//鼠标左键
    {
        if (flag == false) {
            if (timer->isActive())
                return;
            OptionsMenuback *menu = new OptionsMenuback;
            menu->setPos(400,100);
            scene()->addItem(menu);
            return;
        }

        if (timer->isActive())
        {
            sound->stop();
            timer->stop();
            OptionsMenuback *menu = new OptionsMenuback;
            menu->setPos(400,100);
            scene()->addItem(menu);

        }
        else
        {
            sound->play();
            timer->start();
            OptionsMenuback* menu = qgraphicsitem_cast<OptionsMenuback*>(scene()->items(QPointF(400,100)).at(0));
            scene()->removeItem(menu);
            delete menu;
        }
    }
    update();
}

void Button::setFlag(bool flag){
    this->flag = flag;
}
