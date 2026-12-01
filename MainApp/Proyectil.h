#ifndef PROYECTIL_H
#define PROYECTIL_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

// Bala que dispara el helicoptero hacia la derecha
class Proyectil : public QGraphicsPixmapItem{
    public:
        Proyectil(double posicionX, double posicionY);

        void actualizar(double segundosTranscurridos, double avance);
        bool salioDePantalla() const;

    private:
        Animacion animacion;
        double velocidadX = 700;
};

#endif
