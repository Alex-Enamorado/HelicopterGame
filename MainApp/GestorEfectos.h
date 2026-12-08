#ifndef GESTOREFECTOS_H
#define GESTOREFECTOS_H
#include <QGraphicsScene>
#include "Efecto.h"

// Arreglo dinamico de punteros con los efectos que se estan viendo
class GestorEfectos{
    public:
        GestorEfectos(QGraphicsScene *escenaDelJuego);
        ~GestorEfectos();

        void crear(TipoEfecto tipo, double centroX, double centroY);
        void actualizar(double segundosTranscurridos, double avance);
        void vaciar();

    private:
        void destruir(int indice);

        QGraphicsScene *escena;
        Efecto **efectos;   // cada casilla es nullptr o apunta a un efecto creado con new
        int capacidad;
};

#endif
