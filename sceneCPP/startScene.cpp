#include "sceneH/startScene.h"
#include "otherH/AdventureButton.h"
#include "otherH/AdventureButton2.h"
#include "otherH/text.h"

StartScene::StartScene(QObject *parent) : Scene(parent){
    setSound("qrc:/audio/LookupattheSky.mp3");
    setMap(":/images/MainMenu.png");

    setSceneRect(0, 0, 900, 600);

    AdventureButton * adButton1 = new AdventureButton;
    adButton1->setPos(470,70);
    addItem(adButton1);

    AdventureButton2 * adButton2 = new AdventureButton2;
    adButton2->setPos(465,175);
    adButton2->setRotation(4);
    addItem(adButton2);

    Text *library = new Text;
    library->setPos(660,490);
    addItem(library);
}
