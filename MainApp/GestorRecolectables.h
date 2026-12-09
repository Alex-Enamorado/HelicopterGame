#ifndef GESTORRECOLECTABLES_H
#define GESTORRECOLECTABLES_H
#include <QGraphicsScene>
#include "Recolectable.h"

// recolectables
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
        Recolectable **recolectables;   // doble puntero
        int capacidad;
};

#endif
