#ifndef MISIL_H
#define MISIL_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

enum EstadoMisil { VOLANDO, DERRIBADO, TERMINADO };

// misil
class Misil : public QGraphicsPixmapItem{
    public:
        Misil(double centroX, double centroY);

        void actualizar(double segundosTranscurridos, double avance, double objetivoX, double objetivoY);
        bool salioDePantalla() const;
        void derribar(bool porJugador);
        void terminar();
        EstadoMisil getEstado() const;
        bool fueDerribadoPorJugador() const;

    private:
        Animacion animacion;
        QGraphicsPixmapItem *contorno = nullptr;   // contorno
        EstadoMisil estado = VOLANDO;
        double velocidadY = 0;
        bool derribadoPorJugador = false;
};

#endif
