#ifndef COLAMISILES_H
#define COLAMISILES_H
#include "Misil.h"

// Nodo de la cola: guarda un misil y apunta al que se lanzo despues
struct NodoMisil{
    Misil *misil;
    NodoMisil *siguiente;
};

// Cola FIFO con los misiles de las oleadas, en el orden en que se lanzaron.
// Un misil que explota a mitad de la cola solo se marca; sale cuando llega al frente.
class ColaMisiles{
    public:
        ColaMisiles();
        ~ColaMisiles();

        void encolar(Misil *misil);
        Misil *desencolar();
        bool estaVacia() const;
        int getCantidad() const;
        void actualizar(double segundosTranscurridos, double avance, double objetivoX, double objetivoY);
        Misil *buscarImpacto(QGraphicsItem *objetivo) const;
        Misil *buscarDerribado() const;
        bool recibirDisparo(QGraphicsItem *bala);
        void vaciar();

    private:
        NodoMisil *frente;
        NodoMisil *final;
        int cantidad;
};

#endif
