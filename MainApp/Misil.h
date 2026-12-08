#ifndef MISIL_H
#define MISIL_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

enum EstadoMisil { VOLANDO, DERRIBADO, TERMINADO };

// Misil enemigo: entra por la derecha y va corrigiendo su altura hacia el punto
// que calcula el radar del hilo secundario (donde va a estar el helicoptero)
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
        QGraphicsPixmapItem *contorno = nullptr;   // borde rojo (hijo del misil)
        EstadoMisil estado = VOLANDO;
        double velocidadY = 0;
        bool derribadoPorJugador = false;
};

#endif
