#include "otherH/plantIntroCard.h"

PlantIntroCard::PlantIntroCard(QString image,QString intro){
    setBackGround("Almanac_PlantCard.png");
    setImage(image);
    setIntro(intro);
}

void PlantIntroCard::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option);
    Q_UNUSED(widget);
    painter->drawPixmap(QRect(0, 0, 350, 500),*backGround);
    painter->drawPixmap(QRect(120, 60, 100, 100),*image);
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
