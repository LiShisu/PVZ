#ifndef CHOOSESCENE_H
#define CHOOSESCENE_H
#include <QGraphicsScene>

class ChooseScene : public QGraphicsScene{
public:
    ChooseScene();
    ~ChooseScene() override;
    void setMap(QString url);

private:
    QPixmap *map;
};

#endif // CHOOSESCENE_H
