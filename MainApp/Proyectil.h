#ifndef PROYECTIL_H
#define PROYECTIL_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

// Bala del jugador (va a la derecha) o de un enemigo (va hacia donde estaba el jugador)
class Proyectil : public QGraphicsPixmapItem{
    public:
        Proyectil(double centroX, double centroY, double velocidadHorizontal, double velocidadVertical, bool esEnemiga);

        void actualizar(double segundosTranscurridos, double avance);
        bool salioDePantalla() const;

    private:
        Animacion animacion;
        double velocidadX;
        double velocidadY;
        QGraphicsPixmapItem *contorno = nullptr;   // borde rojo (hijo), solo en las balas enemigas
};

#endif
