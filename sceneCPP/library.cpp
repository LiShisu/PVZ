#include "sceneH/library.h"
#include "otherH/backButton.h"

Library::Library(QObject *parent):Scene(parent){
    setSound("qrc:/audio/Ultimate Battle.mp3");
    setMap(":/images/Almanac_IndexBack.png");

    BackButton *back = new BackButton;
    back->setPos(20,540);
    addItem(back);

    setSceneRect(0, 0, 900, 600);
}
