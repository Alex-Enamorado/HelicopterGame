#ifndef GESTOROBSTACULOS_H
#define GESTOROBSTACULOS_H
#include <QGraphicsScene>
#include "Obstaculo.h"

// Crea, mueve y libera los obstaculos usando un arreglo dinamico de punteros
class GestorObstaculos{
    public:
        GestorObstaculos(QGraphicsScene *escenaDelJuego);
        ~GestorObstaculos();

        void crearObstaculo(int probabilidadDron, int probabilidadHeli, int tema);
        void crearRafaga(double centroX, double centroY);
        void actualizar(double segundosTranscurridos, double avance);
        void destruir(int indice);
        void vaciar();

        int getCapacidad() const;
        Obstaculo *getObstaculo(int indice) const;

    private:
        int buscarEspacioLibre() const;

        QGraphicsScene *escena;
        Obstaculo **obstaculos;   // cada casilla es nullptr o apunta a un obstaculo creado con new
        int capacidad;
};

#endif
