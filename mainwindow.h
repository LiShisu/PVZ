#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QTimer>

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    /*
     * explicit 的作用
     * 防止隐式转换：explicit 用于防止编译器自动将一个类型隐式转换为另一个类型。
     * 单参数构造函数：通常用于单参数构造函数，以避免意外的类型转换。
     */
    ~MainWindow() override;
public slots:
    void changeScene();
    //void addZombie();
    //void check();
private:
    //QMediaPlayer *sound;
    //QAudioOutput *audioOutput;
    //QTimer *timer;
    QGraphicsScene *scene;
    //QGraphicsScene *scene1;
    QGraphicsView *view;
};

#endif // MAINWINDOW_H
