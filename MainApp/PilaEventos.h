#ifndef PILAEVENTOS_H
#define PILAEVENTOS_H
#include <QString>

// Nodo de la pila: guarda la descripcion de un evento y apunta al de abajo
struct NodoEvento{
    QString descripcion;
    NodoEvento *siguiente;
};

// Pila LIFO para la bitacora: el ultimo evento que entra es el primero que sale
class PilaEventos{
    public:
        PilaEventos();
        ~PilaEventos();

        void apilar(const QString &descripcion);
        QString desapilar();
        bool estaVacia() const;
        int getCantidad() const;
        void vaciar();

    private:
        NodoEvento *tope;
        int cantidad;
};

#endif
