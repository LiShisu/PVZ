#include "otherH/optionsMenuback.h"
#include "otherH/button.h"
#include "otherH/backButton.h"

OptionsMenuback::OptionsMenuback(){
    setZValue(103);

    BackButton *back = new BackButton(MainWindow::STARTSCENE);
    back->setPos(137,161);
    back->setParentItem(this);
    /*
    Button *b = qgraphicsitem_cast<Button *>(scene()->items(QPointF(970, 20)).at(0));
    Button *button = new Button(*b);
    button->setPos(137,200);
    button->setParentItem(this);
    */

}

QRectF OptionsMenuback::boundingRect() const{
    return QRectF(0,0,412,483);
}

void OptionsMenuback::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget){
    Q_UNUSED(option)
    Q_UNUSED(widget)
    painter->drawPixmap(boundingRect(), QPixmap(":/images/OptionsMenuback.png"),QRectF(0,0,0,0));
}
