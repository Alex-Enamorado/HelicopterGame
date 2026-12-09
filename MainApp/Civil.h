#ifndef CIVIL_H
#define CIVIL_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

// civil
class Civil : public QGraphicsPixmapItem{
    public:
        Civil(double posicionX, double posicionY);

        void actualizar(double segundosTranscurridos, double avance);

    private:
        Animacion animacionSaludar;
};

#endif
