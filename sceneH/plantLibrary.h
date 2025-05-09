#ifndef PLANTLIBRARY_H
#define PLANTLIBRARY_H
#include "scene.h"

class PlantLibrary : public Scene{
public:
    PlantLibrary(QObject *parent = nullptr);

    const static QMap<QString, int> map;
    const static QVector<QString> name;
    const static QVector<int> cost;
    const static QVector<int> cool;
    const static QVector<QString> introduction;
};

#endif // PLANTLIBRARY_H
