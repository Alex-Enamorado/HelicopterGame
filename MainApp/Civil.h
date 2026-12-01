#ifndef CIVIL_H
#define CIVIL_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

// Persona que espera ser rescatada junto al helipad
class Civil : public QGraphicsPixmapItem{
    public:
        Civil(double posicionX, double posicionY);

        void actualizar(double segundosTranscurridos, double avance);

    private:
        Animacion animacionSaludar;
};

#endif
