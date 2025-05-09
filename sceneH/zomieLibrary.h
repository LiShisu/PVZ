#ifndef ZOMIELIBRARY_H
#define ZOMIELIBRARY_H
#include "scene.h"
#include <QMap>

class ZombieLibrary : public Scene{
public:
    ZombieLibrary(QObject *parent = nullptr);

    const static QMap<QString, int> map;
    const static QVector<QString> name;
    const static QVector<QString> introduction;
};
#endif // ZOMIELIBRARY_H
