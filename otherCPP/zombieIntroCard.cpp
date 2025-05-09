#include "otherH/zombieIntroCard.h"

ZombieIntroCard::ZombieIntroCard(QString image,QString intro){
    setBackGround("Almanac_ZombieCard.png");
    setImage(image);
    setIntro(intro);
}

void ZombieIntroCard::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->drawPixmap(QRect(0, 0, 350, 500),*backGround);
    painter->drawPixmap(QRect(65, 50, 180, 180),*image);
    /*
    int fontId = QFontDatabase::addApplicationFont(":/fonts/PublicPixel.otf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (fontFamilies.isEmpty()) qDebug()<<"0000";
    QString fontFamily = fontFamilies.at(0);
    QFont font(fontFamily, 14, QFont::Bold, true);
    painter->setFont(font);
    painter->drawText(QRect(0, 150, 100, 100), Qt::AlignLeft, intro);
*/
}
