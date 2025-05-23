#include "otherH/text.h"
#include <QFont>
#include <QFontDatabase>
#include <QBrush>
#include <QPen>

Text::Text(QGraphicsItem *parent):QGraphicsSimpleTextItem(parent){
}

QRectF Text::boundingRect() const{
    return QRectF(0,0,50,50);
}


void Text::hoverEnterEvent(QGraphicsSceneHoverEvent* event){
    QFont currentFont = font(); // 获取当前字体
    currentFont.setItalic(true);        // 修改属性
    setFont(currentFont);
    QGraphicsItem::hoverEnterEvent(event);
    update();
}

void Text::hoverLeaveEvent(QGraphicsSceneHoverEvent* event){
    QFont currentFont = font(); // 获取当前字体
    currentFont.setItalic(false);        // 修改属性
    setFont(currentFont);
    QGraphicsItem::hoverLeaveEvent(event);
    update();
}

void Text::setName(QString name) {
    int fontId = QFontDatabase::addApplicationFont(":/fonts/fusion-pixel-10px-proportional-zh_hans.otf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (fontFamilies.isEmpty()) {qDebug()<<"无该字体"; return;}
    QString fontFamily = fontFamilies.at(0);
    QFont font(fontFamily, 14, QFont::Thin);
    setFont(font);
    setText(name);
    setPen(QPen(Qt::black));
    setAcceptHoverEvents(true);
}
