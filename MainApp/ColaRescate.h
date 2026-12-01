#ifndef COLARESCATE_H
#define COLARESCATE_H
#include "Civil.h"

// Nodo de la cola: guarda un civil y apunta al siguiente
struct NodoRescate{
    Civil *civil;
    NodoRescate *siguiente;
};

// Cola FIFO hecha con nodos dinamicos: el primero que llega es el primero que sube
class ColaRescate{
    public:
        ColaRescate();
        ~ColaRescate();

        void encolar(Civil *civil);
        Civil *desencolar();
        bool estaVacia() const;
        int getCantidad() const;
        void actualizarCiviles(double segundosTranscurridos, double avance);
        void vaciar();

    private:
        NodoRescate *frente;
        NodoRescate *final;
        int cantidad;
};

#endif
