#ifndef PROYECTIL_H
#define PROYECTIL_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

// bala
class Proyectil : public QGraphicsPixmapItem{
    public:
        Proyectil(double centroX, double centroY, double velocidadHorizontal, double velocidadVertical, bool esEnemiga);

        void actualizar(double segundosTranscurridos, double avance);
        bool salioDePantalla() const;

    private:
        Animacion animacion;
        double velocidadX;
        double velocidadY;
        QGraphicsPixmapItem *contorno = nullptr;   // contorno
};

#endif
