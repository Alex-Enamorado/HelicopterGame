#include "ListaProyectiles.h"

using namespace std;

ListaProyectiles::ListaProyectiles(){
    cabeza = nullptr;
}

ListaProyectiles::~ListaProyectiles(){
    vaciar();
}

// Inserta al inicio de la lista, que es lo mas rapido
void ListaProyectiles::insertar(Proyectil *proyectil){
    NodoProyectil *nuevo = new NodoProyectil;
    nuevo->proyectil = proyectil;
    nuevo->siguiente = cabeza;
    cabeza = nuevo;
}

// Mueve todas las balas y elimina las que salieron por la derecha
void ListaProyectiles::actualizar(double segundosTranscurridos, double avance){
    NodoProyectil *anterior = nullptr;
    NodoProyectil *actual = cabeza;
    while(actual != nullptr){
        actual->proyectil->actualizar(segundosTranscurridos, avance);
        if(actual->proyectil->salioDePantalla()){
            actual = eliminarNodo(anterior, actual);
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

// Si una bala toca un obstaculo, la bala desaparece; si era un dron, queda derribado
// (Juego hace la explosion y lo libera)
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
            actual = eliminarNodo(anterior, actual);
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

// Las balas del jugador tambien derriban misiles; la bala que pega desaparece
void ListaProyectiles::revisarImpactosMisiles(ColaMisiles &misiles){
    NodoProyectil *anterior = nullptr;
    NodoProyectil *actual = cabeza;
    while(actual != nullptr){
        if(misiles.recibirDisparo(actual->proyectil)){
            actual = eliminarNodo(anterior, actual);
        } else {
            anterior = actual;
            actual = actual->siguiente;
        }
    }
}

// Busca la primera bala que toca al objetivo (por ejemplo el helicoptero), la borra y avisa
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

void ListaProyectiles::vaciar(){
    while(cabeza != nullptr){
        eliminarNodo(nullptr, cabeza);
    }
}

// Desconecta el nodo de la lista, libera la bala y el nodo, y devuelve el siguiente
NodoProyectil *ListaProyectiles::eliminarNodo(NodoProyectil *anterior, NodoProyectil *actual){
    NodoProyectil *siguiente = actual->siguiente;
    if(anterior == nullptr){
        cabeza = siguiente;
    } else {
        anterior->siguiente = siguiente;
    }

    delete actual->proyectil;
    delete actual;
    return siguiente;
}

// Devuelve el indice del obstaculo que toca la bala, o -1 si no toca ninguno
int ListaProyectiles::buscarImpacto(Proyectil *proyectil, GestorObstaculos &gestorObstaculos) const{
    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        // Un obstaculo ya derribado no puede volver a recibir una bala
        if(obstaculo != nullptr && obstaculo->detieneBalas() && !obstaculo->estaDerribado()
           && proyectil->collidesWithItem(obstaculo)){
            return i;
        }
    }
    return -1;
}
