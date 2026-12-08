#ifndef GESTORRECOLECTABLES_H
#define GESTORRECOLECTABLES_H
#include <QGraphicsScene>
#include "Recolectable.h"

// Arreglo dinamico de punteros con los recolectables que hay en pantalla
class GestorRecolectables{
    public:
        GestorRecolectables(QGraphicsScene *escenaDelJuego);
        ~GestorRecolectables();

        void crear(TipoRecolectable tipo, double centroX, double centroY);
        void actualizar(double segundosTranscurridos, double avance);
        bool recoger(QGraphicsItem *helicoptero, TipoRecolectable &tipoRecogido);
        void vaciar();

    private:
        void destruir(int indice);

        QGraphicsScene *escena;
        Recolectable **recolectables;   // cada casilla es nullptr o apunta a uno creado con new
        int capacidad;
};

#endif
