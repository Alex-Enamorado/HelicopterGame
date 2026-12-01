#ifndef OBSTACULO_H
#define OBSTACULO_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

enum TipoObstaculo { TORRE, CASA, DRON };

// Obstaculo del escenario: estatico (torre, casa) o dinamico (dron).
// TORRE es el obstaculo alto y CASA el bajo; su imagen depende del escenario
class Obstaculo : public QGraphicsPixmapItem{
    public:
        Obstaculo(TipoObstaculo tipoDeObstaculo, double posicionX, int tema);

        void actualizar(double segundosTranscurridos, double avance);
        bool salioDePantalla() const;
        bool esDestructible() const;
        void derribar(bool porJugador);
        bool estaDerribado() const;
        bool fueDerribadoPorJugador() const;

    private:
        TipoObstaculo tipo;
        Animacion animacion;
        double velocidadX = 0;
        double velocidadY = 0;
        bool derribado = false;           // se marca aqui y Juego lo borra despues
        bool derribadoPorJugador = false;
};

#endif
