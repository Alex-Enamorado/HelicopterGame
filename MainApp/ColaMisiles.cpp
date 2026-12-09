#include "ColaMisiles.h"

using namespace std;

ColaMisiles::ColaMisiles(){
    frente = nullptr;
    final = nullptr;
}

ColaMisiles::~ColaMisiles(){
    vaciar();
}

// encolar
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
}

// desencolar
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
    return misil;
}

bool ColaMisiles::estaVacia() const{
    return frente == nullptr;
}

// mover misiles
void ColaMisiles::actualizar(double segundosTranscurridos, double avance, double objetivoX, double objetivoY){
    NodoMisil *actual = frente;
    while(actual != nullptr){
        Misil *misil = actual->misil;
        misil->actualizar(segundosTranscurridos, avance, objetivoX, objetivoY);
        // se fue
        if(misil->getEstado() == VOLANDO){
            if(misil->salioDePantalla()){
                misil->terminar();
            }
        }
        actual = actual->siguiente;
    }

    // sacar terminados
    while(!estaVacia()){
        // el primero sigue
        if(frente->misil->getEstado() != TERMINADO){
            break;
        }
        Misil *misil = desencolar();
        delete misil;
    }
}

// choque misil
Misil *ColaMisiles::buscarImpacto(QGraphicsItem *objetivo) const{
    NodoMisil *actual = frente;
    while(actual != nullptr){
        Misil *misil = actual->misil;
        if(misil->getEstado() == VOLANDO){
            if(misil->collidesWithItem(objetivo)){
                return misil;
            }
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

// misil derribado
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

// bala vs misil
bool ColaMisiles::recibirDisparo(QGraphicsItem *bala){
    Misil *misil = buscarImpacto(bala);
    if(misil == nullptr){
        return false;
    }
    misil->derribar(true);
    return true;
}

// liberar memoria
void ColaMisiles::vaciar(){
    while(!estaVacia()){
        Misil *misil = desencolar();
        delete misil;
    }
}
