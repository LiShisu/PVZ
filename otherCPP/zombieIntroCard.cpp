#include "otherH/zombieIntroCard.h"

ZombieIntroCard::ZombieIntroCard(QString image,QString intro){
    setBackGround("Almanac_ZombieCard.png");
    setImage(image);
    setIntro(intro);

    QGraphicsTextItem *textItem = new QGraphicsTextItem();
    textItem->setPlainText(intro);
    textItem->setParentItem(this);
    textItem->setPos(30,300);
    textItem->setTextWidth(280);
    int fontId = QFontDatabase::addApplicationFont(":/fonts/fusion-pixel-10px-proportional-zh_hans.otf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (fontFamilies.isEmpty()) {qDebug()<<"无该字体"; return;}
    QString fontFamily = fontFamilies.at(0);
    QFont font(fontFamily, 10, QFont::Bold);
    textItem->setFont(font);
    textItem->setDefaultTextColor(Qt::black);
    /*
    QTextDocument *doc = textItem->document();
    QTextOption option = doc->defaultTextOption();
    option.setWrapMode(QTextOption::WordWrap);  // 按单词换行
    doc->setDefaultTextOption(option);
*/
    textItem->setTextInteractionFlags(Qt::NoTextInteraction);  // 禁用编辑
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
