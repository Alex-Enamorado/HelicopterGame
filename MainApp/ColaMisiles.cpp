#include "ColaMisiles.h"

using namespace std;

ColaMisiles::ColaMisiles(){
    frente = nullptr;
    final = nullptr;
    cantidad = 0;
}

ColaMisiles::~ColaMisiles(){
    vaciar();
}

// El misil recien lanzado queda al final de la cola
void ColaMisiles::encolar(Misil *misil){
    NodoMisil *nuevo = new NodoMisil;
    nuevo->misil = misil;
    nuevo->siguiente = nullptr;

    if(estaVacia()){
        frente = nuevo;
    } else {
        final->siguiente = nuevo;
    }
    final = nuevo;
    cantidad++;
}

// Saca el misil del frente; borra el nodo y devuelve el misil para que quien llama lo libere
Misil *ColaMisiles::desencolar(){
    if(estaVacia()){
        return nullptr;
    }

    NodoMisil *nodoSale = frente;
    Misil *misil = nodoSale->misil;
    frente = frente->siguiente;
    if(frente == nullptr){
        final = nullptr;
    }

    delete nodoSale;
    cantidad--;
    return misil;
}

bool ColaMisiles::estaVacia() const{
    return frente == nullptr;
}

int ColaMisiles::getCantidad() const{
    return cantidad;
}

// Mueve todos los misiles; despues saca por el frente los que ya terminaron
void ColaMisiles::actualizar(double segundosTranscurridos, double avance, double objetivoX, double objetivoY){
    NodoMisil *actual = frente;
    while(actual != nullptr){
        actual->misil->actualizar(segundosTranscurridos, avance, objetivoX, objetivoY);
        if(actual->misil->getEstado() == VOLANDO && actual->misil->salioDePantalla()){
            actual->misil->terminar();
        }
        actual = actual->siguiente;
    }

    // Solo se sale por el frente: si el primero sigue volando, los de atras esperan
    while(!estaVacia() && frente->misil->getEstado() == TERMINADO){
        Misil *misil = desencolar();
        delete misil;
    }
}

// Devuelve el primer misil en vuelo que toca al objetivo, o nullptr
Misil *ColaMisiles::buscarImpacto(QGraphicsItem *objetivo) const{
    NodoMisil *actual = frente;
    while(actual != nullptr){
        if(actual->misil->getEstado() == VOLANDO && actual->misil->collidesWithItem(objetivo)){
            return actual->misil;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

// Devuelve el primer misil marcado como derribado (pendiente de explotar), o nullptr
Misil *ColaMisiles::buscarDerribado() const{
    NodoMisil *actual = frente;
    while(actual != nullptr){
        if(actual->misil->getEstado() == DERRIBADO){
            return actual->misil;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

// Si la bala toca un misil en vuelo, el misil queda derribado por el jugador
bool ColaMisiles::recibirDisparo(QGraphicsItem *bala){
    Misil *misil = buscarImpacto(bala);
    if(misil == nullptr){
        return false;
    }
    misil->derribar(true);
    return true;
}

// Libera todos los nodos y los misiles que quedaban
void ColaMisiles::vaciar(){
    while(!estaVacia()){
        Misil *misil = desencolar();
        delete misil;
    }
}
