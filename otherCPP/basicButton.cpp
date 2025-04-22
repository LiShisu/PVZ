#include "otherH/basicButton.h"

BasicButton::BasicButton(){
    image = nullptr;
    width = 154;
    height = 37;
    text=nullptr;
}

BasicButton::~BasicButton(){
    delete image;
    image = nullptr;
}

QRectF BasicButton::boundingRect() const{
    return QRectF(0,0,width,height);
}

void BasicButton::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option);
    Q_UNUSED(widget);

    painter->drawPixmap(QRect(0,0,width,height),*image);
    if (text == nullptr) return;
    int fontId = QFontDatabase::addApplicationFont(":/fonts/fusion-pixel-10px-proportional-zh_hans.otf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (fontFamilies.isEmpty()) {qDebug()<<"无该字体"; return;}
    QString fontFamily = fontFamilies.at(0);
    QFont font(fontFamily, 14, QFont::Bold, true);
    painter->setPen(Qt::green);
    painter->setFont(font);
    painter->drawText(boundingRect(), Qt::AlignCenter, text);
}

void BasicButton::setImage(QString url){
    if (image != nullptr)
        delete image;
    image = new QPixmap(url);
}

void BasicButton::setText(QString text){
    this->text=text;
}
