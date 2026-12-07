#ifndef OBSTACULO_H
#define OBSTACULO_H
#include <QGraphicsPixmapItem>
#include <QString>
#include "Animacion.h"

enum TipoObstaculo { TORRE, CASA, DRON, HELI_ENEMIGO, RAFAGA };

// Obstaculo del escenario: estatico (torre, casa) o dinamico (dron, helicoptero enemigo).
// TORRE es el obstaculo alto y CASA el bajo; su imagen depende del escenario.
// RAFAGA es la explosion de la artilleria: primero avisa y despues hace dano
class Obstaculo : public QGraphicsPixmapItem{
    public:
        Obstaculo(TipoObstaculo tipoDeObstaculo, double posicionX, int tema);

        void actualizar(double segundosTranscurridos, double avance);
        bool salioDePantalla() const;
        void colocarCentro(double centroX, double centroY);
        bool termino() const;
        bool esPeligroso() const;
        bool detieneBalas() const;
        bool esDestructible() const;
        bool puedeDisparar() const;
        bool listoParaDisparar(double segundosTranscurridos, double intervalo);
        void derribar(bool porJugador);
        bool estaDerribado() const;
        bool fueDerribadoPorJugador() const;
        QString descripcionDerribo() const;
        QString descripcionChoque() const;
        int getPuntos() const;
        int getMonedas() const;

    private:
        TipoObstaculo tipo;
        Animacion animacion;
        double velocidadX = 0;
        double velocidadY = 0;
        double rapidezVertical = 0;       // los que vuelan rebotan entre dos alturas
        double limiteArriba = 0;
        double limiteAbajo = 0;
        double tiempoParaDisparar = 1.0;
        double tiempoVida = 0;            // solo lo usa la rafaga de artilleria
        bool derribado = false;           // se marca aqui y Juego lo borra despues
        bool derribadoPorJugador = false;
};

#endif
