#include "PilaEventos.h"

using namespace std;

PilaEventos::PilaEventos(){
    tope = nullptr;
    cantidad = 0;
}

PilaEventos::~PilaEventos(){
    vaciar();
}

// El nuevo evento queda encima de todos
void PilaEventos::apilar(const QString &descripcion){
    NodoEvento *nuevo = new NodoEvento;
    nuevo->descripcion = descripcion;
    nuevo->siguiente = tope;
    tope = nuevo;
    cantidad++;
}

// Saca el evento de arriba (el mas reciente) y libera su nodo
QString PilaEventos::desapilar(){
    if(estaVacia()){
        return "";
    }

    NodoEvento *nodoSale = tope;
    QString descripcion = nodoSale->descripcion;
    tope = tope->siguiente;
    delete nodoSale;
    cantidad--;
    return descripcion;
}

bool PilaEventos::estaVacia() const{
    return tope == nullptr;
}

int PilaEventos::getCantidad() const{
    return cantidad;
}

void PilaEventos::vaciar(){
    while(!estaVacia()){
        desapilar();
    }
}
