#ifndef PILAEVENTOS_H
#define PILAEVENTOS_H
#include <QString>

// nodo
struct NodoEvento{
    QString descripcion;
    NodoEvento *siguiente;
};

// pila bitacora
class PilaEventos{
    public:
        PilaEventos();
        ~PilaEventos();

        void apilar(const QString &descripcion);
        QString desapilar();
        bool estaVacia() const;
        void vaciar();

    private:
        NodoEvento *tope;
};

#endif
