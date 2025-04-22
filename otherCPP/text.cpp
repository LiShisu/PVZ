#include "otherH/text.h"
#include "mainwindow.h"
#include <QFont>
#include <QFontDatabase>
#include <QBrush>
#include <QPen>

Text::Text(QGraphicsItem *parent):QGraphicsSimpleTextItem(parent){
    int fontId = QFontDatabase::addApplicationFont(":/fonts/fusion-pixel-10px-proportional-zh_hans.otf");
    QStringList fontFamilies = QFontDatabase::applicationFontFamilies(fontId);
    if (fontFamilies.isEmpty()) {qDebug()<<"无该字体"; return;}
    QString fontFamily = fontFamilies.at(0);
    QFont font(fontFamily, 14, QFont::Thin);
    setFont(font);
    setText("图鉴");
    setPen(QPen(Qt::black));
    setAcceptHoverEvents(true);
}

Text::~Text(){

}

QRectF Text::boundingRect() const{
    return QRectF(0,0,50,50);
}

void Text::mousePressEvent(QGraphicsSceneMouseEvent *event){
    event->accept();
    MainWindow* mainWindow = qobject_cast<MainWindow*>(scene()->parent());
    if (mainWindow == nullptr) {
        qDebug() << "mainWindow对象转换失败或未找到";
        return;
    }
    QTimer::singleShot(300,mainWindow,[mainWindow](){
        mainWindow->changeOtherScene(MainWindow::LIBRARY);
    });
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
