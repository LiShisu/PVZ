#ifndef LIBRARY_H
#define LIBRARY_H
#include "scene.h"

class Library : public Scene{
    Q_OBJECT
public:
    Library(QObject *parent = nullptr);
};

#endif // LIBRARY_H
