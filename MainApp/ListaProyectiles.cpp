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
            // Se guarda el siguiente antes de borrar, porque despues el nodo ya no existe
            NodoProyectil *siguiente = actual->siguiente;
            eliminarNodo(anterior, actual);
            actual = siguiente;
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
            // Se guarda el siguiente antes de borrar, porque despues el nodo ya no existe
            NodoProyectil *siguiente = actual->siguiente;
            eliminarNodo(anterior, actual);
            actual = siguiente;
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
            // Se guarda el siguiente antes de borrar, porque despues el nodo ya no existe
            NodoProyectil *siguiente = actual->siguiente;
            eliminarNodo(anterior, actual);
            actual = siguiente;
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

// Borra siempre el primer nodo hasta que la lista queda vacia
void ListaProyectiles::vaciar(){
    while(cabeza != nullptr){
        eliminarNodo(nullptr, cabeza);
    }
}

// Desconecta el nodo de la lista y libera la bala y el nodo.
// Si no hay anterior, el que se borra es la cabeza
void ListaProyectiles::eliminarNodo(NodoProyectil *anterior, NodoProyectil *actual){
    if(anterior == nullptr){
        cabeza = actual->siguiente;
    } else {
        anterior->siguiente = actual->siguiente;
    }

    delete actual->proyectil;
    delete actual;
}

// Devuelve el indice del obstaculo que toca la bala, o -1 si no toca ninguno
int ListaProyectiles::buscarImpacto(Proyectil *proyectil, GestorObstaculos &gestorObstaculos) const{
    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo == nullptr){
            continue;
        }
        // Las balas atraviesan la artilleria, y un obstaculo ya derribado no recibe otra bala
        if(!obstaculo->detieneBalas() || obstaculo->estaDerribado()){
            continue;
        }
        if(proyectil->collidesWithItem(obstaculo)){
            return i;
        }
    }
    return -1;
}
