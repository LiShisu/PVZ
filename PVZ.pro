#-------------------------------------------------
#
# Project created by QtCreator 2019-12-18T09:32:14
#
#-------------------------------------------------

QT       += core gui multimedia
QT       += multimedia
# CONFIG += clazy
# CLANG_ANALYZER_CPP_PATH = clazy-standalone
# QMAKE_CXXFLAGS += -frtti

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = PVZ
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    otherCPP/AdventureButton.cpp \
    otherCPP/AdventureButton2.cpp \
    otherCPP/backButton.cpp \
    otherCPP/basicButton.cpp \
    otherCPP/exitText.cpp \
    otherCPP/goLibraryText.cpp \
    otherCPP/introCard.cpp \
    otherCPP/libraryItem.cpp \
    otherCPP/optionsMenuback.cpp \
    otherCPP/plantIntroCard.cpp \
    otherCPP/plantLibraryButton.cpp \
    otherCPP/startButton.cpp \
    otherCPP/text.cpp \
    otherCPP/zombieIntroCard.cpp \
    otherCPP/zombieLibraryButton.cpp \
    plantCPP/doomShroom.cpp \
    plantCPP/sunflower.cpp \
    plantCPP/plant.cpp \
    plantCPP/chomper.cpp \
    plantCPP/wallnut.cpp \
    plantCPP/peashooter.cpp \
    plantCPP/cherrybomb.cpp \
    plantCPP/repeater.cpp \
    plantCPP/snowpea.cpp \
    plantCPP/potatomine.cpp \
    sceneCPP/library.cpp \
    sceneCPP/manageScene.cpp \
    sceneCPP/plantLibrary.cpp \
    sceneCPP/scene.cpp \
    sceneCPP/scenePlay.cpp \
    sceneCPP/startScene.cpp \
    sceneCPP/zomieLibrary.cpp \
    zombieCPP/flagzombie.cpp \
    zombieCPP/newspaperzombie.cpp \
    zombieCPP/polevaultingzombie.cpp \
    zombieCPP/zombie.cpp \
    zombieCPP/basiczombie.cpp \
    zombieCPP/bucketzombie.cpp \
    zombieCPP/conezombie.cpp \
    zombieCPP/footballzombie.cpp \
    zombieCPP/screenzombie.cpp \
    otherCPP/other.cpp \
    otherCPP/pea.cpp \
    otherCPP/card.cpp \
    otherCPP/shop.cpp \
    otherCPP/sun.cpp \
    otherCPP/map.cpp \
    otherCPP/shovel.cpp \
    otherCPP/button.cpp \
    otherCPP/plantChoose.cpp \
    otherCPP/mower.cpp


HEADERS += \
    mainwindow.h \
    otherH/AdventureButton.h \
    otherH/AdventureButton2.h \
    otherH/backButton.h \
    otherH/basicButton.h \
    otherH/exitText.h \
    otherH/goLibraryText.h \
    otherH/introCard.h \
    otherH/libraryItem.h \
    otherH/optionsMenuback.h \
    otherH/plantChoose.h \
    otherH/plantIntroCard.h \
    otherH/plantLibraryButton.h \
    otherH/startButton.h \
    otherH/text.h \
    otherH/zombieIntroCard.h \
    otherH/zombieLibraryButton.h \
    plantH/doomShroom.h \
    plantH/sunflower.h \
    plantH/plant.h \
    plantH/chomper.h \
    plantH/wallnut.h \
    plantH/peashooter.h \
    plantH/cherrybomb.h \
    plantH/repeater.h \
    plantH/snowpea.h \
    plantH/potatomine.h \
    sceneH/library.h \
    sceneH/manageScene.h \
    sceneH/plantLibrary.h \
    sceneH/scene.h \
    sceneH/scenePlay.h \
    sceneH/startScene.h \
    sceneH/zomieLibrary.h \
    zombieH/flagzombie.h \
    zombieH/newspaperzombie.h \
    zombieH/polevaultingzombie.h \
    zombieH/zombie.h \
    zombieH/bucketzombie.h \
    zombieH/conezombie.h \
    zombieH/footballzombie.h \
    zombieH/basiczombie.h \
    zombieH/screenzombie.h \
    otherH/other.h \
    otherH/pea.h \
    otherH/card.h \
    otherH/shop.h \
    otherH/sun.h \
    otherH/map.h \
    otherH/shovel.h \
    otherH/button.h \
    otherH/mower.h


# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    audio.qrc \
    fonts.qrc \
    images.qrc

RC_ICONS += \
    ICO.ico
