#ifndef COLAMISILES_H
#define COLAMISILES_H
#include "Misil.h"

// nodo
struct NodoMisil{
    Misil *misil;
    NodoMisil *siguiente;
};

// cola misiles
class ColaMisiles{
    public:
        ColaMisiles();
        ~ColaMisiles();

        void encolar(Misil *misil);
        Misil *desencolar();
        bool estaVacia() const;
        void actualizar(double segundosTranscurridos, double avance, double objetivoX, double objetivoY);
        Misil *buscarImpacto(QGraphicsItem *objetivo) const;
        Misil *buscarDerribado() const;
        bool recibirDisparo(QGraphicsItem *bala);
        void vaciar();

    private:
        NodoMisil *frente;
        NodoMisil *final;
};

#endif
