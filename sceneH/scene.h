#ifndef SCENE_H
#define SCENE_H
#include <QGraphicsScene>
#include <QMediaPlayer>
#include <QAudioOutput>


class Scene : public QGraphicsScene{
    Q_OBJECT
public:
    explicit Scene(QObject *parent = nullptr);
    virtual ~Scene();
    void setMap(QString url);
    void setSound(QString url);
    //void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

protected:
    QPixmap *map;
    QMediaPlayer *sound;
    QAudioOutput *audioOutput;
};

#endif // SCENE_H
