#ifndef GESTOREFECTOS_H
#define GESTOREFECTOS_H
#include <QGraphicsScene>
#include "Efecto.h"

// efectos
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
        Efecto **efectos;   // doble puntero
        int capacidad;
};

#endif
