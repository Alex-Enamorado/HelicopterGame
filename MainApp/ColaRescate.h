#ifndef COLARESCATE_H
#define COLARESCATE_H
#include "Civil.h"

// nodo
struct NodoRescate{
    Civil *civil;
    NodoRescate *siguiente;
};

// cola civiles
class ColaRescate{
    public:
        ColaRescate();
        ~ColaRescate();

        void encolar(Civil *civil);
        Civil *desencolar();
        bool estaVacia() const;
        void actualizarCiviles(double segundosTranscurridos, double avance);
        void vaciar();

    private:
        NodoRescate *frente;
        NodoRescate *final;
};

#endif
