#include "ColaRescate.h"

using namespace std;

ColaRescate::ColaRescate(){
    frente = nullptr;
    final = nullptr;
    cantidad = 0;
}

ColaRescate::~ColaRescate(){
    vaciar();
}

// Agrega un civil al final de la cola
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
    cantidad++;
}

// Saca el civil del frente; borra el nodo pero devuelve el civil para que lo maneje quien llama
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
    cantidad--;
    return civil;
}

bool ColaRescate::estaVacia() const{
    return frente == nullptr;
}

int ColaRescate::getCantidad() const{
    return cantidad;
}

// Recorre la cola del frente al final moviendo a cada civil
void ColaRescate::actualizarCiviles(double segundosTranscurridos, double avance){
    NodoRescate *actual = frente;
    while(actual != nullptr){
        actual->civil->actualizar(segundosTranscurridos, avance);
        actual = actual->siguiente;
    }
}

// Libera todos los nodos y los civiles que quedaban esperando
void ColaRescate::vaciar(){
    while(!estaVacia()){
        Civil *civil = desencolar();
        delete civil;
    }
}
