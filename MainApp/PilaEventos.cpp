#include "PilaEventos.h"

using namespace std;

PilaEventos::PilaEventos(){
    tope = nullptr;
}

PilaEventos::~PilaEventos(){
    vaciar();
}

// apilar
void PilaEventos::apilar(const QString &descripcion){
    NodoEvento *nuevo = new NodoEvento;
    nuevo->descripcion = descripcion;
    nuevo->siguiente = tope;
    tope = nuevo;
}

// desapilar
QString PilaEventos::desapilar(){
    if(estaVacia()){
        return "";
    }

    NodoEvento *nodoSale = tope;
    QString descripcion = nodoSale->descripcion;
    tope = tope->siguiente;
    delete nodoSale;
    return descripcion;
}

bool PilaEventos::estaVacia() const{
    return tope == nullptr;
}

void PilaEventos::vaciar(){
    while(!estaVacia()){
        desapilar();
    }
}
