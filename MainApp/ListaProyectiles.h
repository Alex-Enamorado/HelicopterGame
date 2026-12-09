#ifndef LISTAPROYECTILES_H
#define LISTAPROYECTILES_H
#include "Proyectil.h"
#include "GestorObstaculos.h"
#include "ColaMisiles.h"

// nodo
struct NodoProyectil{
    Proyectil *proyectil;
    NodoProyectil *siguiente;
};

// lista enlazada
class ListaProyectiles{
    public:
        ListaProyectiles();
        ~ListaProyectiles();

        void insertar(Proyectil *proyectil);
        void actualizar(double segundosTranscurridos, double avance);
        void revisarImpactos(GestorObstaculos &gestorObstaculos);
        bool revisarImpactoCon(QGraphicsItem *objetivo);
        void revisarImpactosMisiles(ColaMisiles &misiles);
        void vaciar();

    private:
        void eliminarNodo(NodoProyectil *anterior, NodoProyectil *actual);
        int buscarImpacto(Proyectil *proyectil, GestorObstaculos &gestorObstaculos) const;

        NodoProyectil *cabeza;
};

#endif
