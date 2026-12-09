#ifndef PUNTORESCATE_H
#define PUNTORESCATE_H
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include "ColaRescate.h"

// punto rescate
class PuntoRescate{
    public:
        PuntoRescate(QGraphicsScene *escena, double posicionX, int cantidadCiviles);
        ~PuntoRescate();

        void actualizar(double segundosTranscurridos, double avance);
        bool estaSobreHelipad(QGraphicsPixmapItem *helicoptero) const;
        double getAlturaHelipad() const;
        bool salioDePantalla() const;
        bool tieneCiviles() const;
        void subirCivil();

    private:
        QGraphicsPixmapItem *helipad;
        ColaRescate civilesEsperando;
};

#endif
