#include "ListaProyectiles.h"

using namespace std;

ListaProyectiles::ListaProyectiles(){
    cabeza = nullptr;
}

ListaProyectiles::~ListaProyectiles(){
    vaciar();
}

// insertar inicio
void ListaProyectiles::insertar(Proyectil *proyectil){
    NodoProyectil *nuevo = new NodoProyectil;
    nuevo->proyectil = proyectil;
    nuevo->siguiente = cabeza;
    cabeza = nuevo;
}

// mover balas
void ListaProyectiles::actualizar(double segundosTranscurridos, double avance){
    NodoProyectil *anterior = nullptr;
    NodoProyectil *actual = cabeza;
    while(actual != nullptr){
        actual->proyectil->actualizar(segundosTranscurridos, avance);
        if(actual->proyectil->salioDePantalla()){
            // guardar siguiente
            NodoProyectil *siguiente = actual->siguiente;
            eliminarNodo(anterior, actual);
            actual = siguiente;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

// bala vs obstaculo
void ListaProyectiles::revisarImpactos(GestorObstaculos &gestorObstaculos){
    NodoProyectil *anterior = nullptr;
    NodoProyectil *actual = cabeza;
    while(actual != nullptr){
        int indiceImpacto = buscarImpacto(actual->proyectil, gestorObstaculos);
        if(indiceImpacto != -1){
            Obstaculo *obstaculo = gestorObstaculos.getObstaculo(indiceImpacto);
            if(obstaculo->esDestructible()){
                obstaculo->derribar(true);
            }
            // guardar siguiente
            NodoProyectil *siguiente = actual->siguiente;
            eliminarNodo(anterior, actual);
            actual = siguiente;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

// bala vs misil
void ListaProyectiles::revisarImpactosMisiles(ColaMisiles &misiles){
    NodoProyectil *anterior = nullptr;
    NodoProyectil *actual = cabeza;
    while(actual != nullptr){
        if(misiles.recibirDisparo(actual->proyectil)){
            // guardar siguiente
            NodoProyectil *siguiente = actual->siguiente;
            eliminarNodo(anterior, actual);
            actual = siguiente;
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

// bala vs heli
bool ListaProyectiles::revisarImpactoCon(QGraphicsItem *objetivo){
    NodoProyectil *anterior = nullptr;
    NodoProyectil *actual = cabeza;
    while(actual != nullptr){
        if(actual->proyectil->collidesWithItem(objetivo)){
            eliminarNodo(anterior, actual);
            return true;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
    return false;
}

// liberar memoria
void ListaProyectiles::vaciar(){
    while(cabeza != nullptr){
        eliminarNodo(nullptr, cabeza);
    }
}

// eliminar nodo
void ListaProyectiles::eliminarNodo(NodoProyectil *anterior, NodoProyectil *actual){
    if(anterior == nullptr){
        cabeza = actual->siguiente;
    } else {
        anterior->siguiente = actual->siguiente;
    }

    delete actual->proyectil;
    delete actual;
}

// buscar choque
int ListaProyectiles::buscarImpacto(Proyectil *proyectil, GestorObstaculos &gestorObstaculos) const{
    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo == nullptr){
            continue;
        }
        // artilleria
        if(!obstaculo->detieneBalas()){
            continue;
        }
        // ya derribado
        if(obstaculo->estaDerribado()){
            continue;
        }
        if(proyectil->collidesWithItem(obstaculo)){
            return i;
        }
    }
    return -1;
}
