#include "ColaRescate.h"

using namespace std;

ColaRescate::ColaRescate(){
    frente = nullptr;
    final = nullptr;
}

ColaRescate::~ColaRescate(){
    vaciar();
}

// encolar
void ColaRescate::encolar(Civil *civil){
    NodoRescate *nuevo = new NodoRescate;
    nuevo->civil = civil;
    nuevo->siguiente = nullptr;

    if(estaVacia()){
        frente = nuevo;
    } else {
        final->siguiente = nuevo;
    }
    final = nuevo;
}

// desencolar
Civil *ColaRescate::desencolar(){
    if(estaVacia()){
        return nullptr;
    }

    NodoRescate *nodoSale = frente;
    Civil *civil = nodoSale->civil;
    frente = frente->siguiente;
    if(frente == nullptr){
        final = nullptr;
    }

    delete nodoSale;
    return civil;
}

bool ColaRescate::estaVacia() const{
    return frente == nullptr;
}

// mover civiles
void ColaRescate::actualizarCiviles(double segundosTranscurridos, double avance){
    NodoRescate *actual = frente;
    while(actual != nullptr){
        actual->civil->actualizar(segundosTranscurridos, avance);
        actual = actual->siguiente;
    }
}

// liberar memoria
void ColaRescate::vaciar(){
    while(!estaVacia()){
        Civil *civil = desencolar();
        delete civil;
    }
}
