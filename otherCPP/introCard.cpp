#include "otherH/introCard.h"

IntroCard::IntroCard(){
    image = nullptr;
    backGround = nullptr;
    intro = "";
}

IntroCard::~IntroCard(){
    delete image;
    delete backGround;

    image = nullptr;
    backGround = nullptr;
}

QRectF IntroCard::boundingRect() const{
    return QRectF(0,0,350,500);
}

void IntroCard::setBackGround(QString url){
    delete backGround;
    backGround = new QPixmap(":/images/"+url);
}
void IntroCard::setIntro(QString Intro){
    intro = Intro;
}
void IntroCard::setImage(QString url){
    delete image;
    image = new QPixmap(":/images/"+url+".png");
}
