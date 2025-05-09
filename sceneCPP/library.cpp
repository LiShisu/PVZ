#include "sceneH/library.h"
#include "otherH/backButton.h"
#include "otherH/plantLibraryButton.h"
#include "otherH/zombieLibraryButton.h"

Library::Library(QObject *parent):Scene(parent){
    setSound("Ultimate Battle");
    setMap("Almanac_IndexBack.png");

    BackButton *back = new BackButton(MainWindow::STARTSCENE);
    back->setPos(20,540);
    addItem(back);
    PlantLibraryButton *pButton = new PlantLibraryButton;
    pButton->setPos(130,200);
    addItem(pButton);
    ZombieLibraryButton *zButton = new ZombieLibraryButton;
    zButton->setPos(480,130);
    addItem(zButton);
}
