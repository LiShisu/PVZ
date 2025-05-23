#include "sceneH/startScene.h"
#include "otherH/AdventureButton.h"
#include "otherH/AdventureButton2.h"
#include "otherH/goLibraryText.h"
#include "otherH/exitText.h"

StartScene::StartScene(QObject *parent) : Scene(parent){
    setSound("LookupattheSky");
    setMap("MainMenu.png");

    AdventureButton * adButton1 = new AdventureButton;
    adButton1->setPos(470,70);
    addItem(adButton1);

    AdventureButton2 * adButton2 = new AdventureButton2;
    adButton2->setPos(465,175);
    adButton2->setRotation(4);
    addItem(adButton2);

    GoLibraryText *library = new GoLibraryText;
    library->setPos(660,490);
    addItem(library);

    ExitText *exit = new ExitText;
    exit->setPos(743,514);
    addItem(exit);
}

