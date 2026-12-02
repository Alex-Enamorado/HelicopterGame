#ifndef LISTAPROYECTILES_H
#define LISTAPROYECTILES_H
#include "Proyectil.h"
#include "GestorObstaculos.h"
#include "ColaMisiles.h"

// Nodo de la lista: guarda una bala y apunta a la siguiente
struct NodoProyectil{
    Proyectil *proyectil;
    NodoProyectil *siguiente;
};

// Lista enlazada simple con las balas que estan volando (se usa una para el jugador y otra para los enemigos)
class ListaProyectiles{
    public:
        ListaProyectiles();
        ~ListaProyectiles();

        void insertar(Proyectil *proyectil);
        void actualizar(double segundosTranscurridos, double avance);
        int revisarImpactos(GestorObstaculos &gestorObstaculos);
        bool revisarImpactoCon(QGraphicsItem *objetivo);
        int revisarImpactosMisiles(ColaMisiles &misiles);
        void vaciar();
        int getCantidad() const;

    private:
        NodoProyectil *eliminarNodo(NodoProyectil *anterior, NodoProyectil *actual);
        int buscarImpacto(Proyectil *proyectil, GestorObstaculos &gestorObstaculos) const;

        NodoProyectil *cabeza;
        int cantidad;
};

#endif
