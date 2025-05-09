#ifndef INTROCARD_H
#define INTROCARD_H
#include "other.h"

class IntroCard : public Other{
public:
    IntroCard();
    virtual ~IntroCard();
    QRectF boundingRect() const override;
    void setBackGround(QString url);
    void setIntro(QString Intro);
    void setImage(QString url);

protected:
    QPixmap *image;
    QPixmap *backGround;
    QString intro;
};

#endif // INTROCARD_H
