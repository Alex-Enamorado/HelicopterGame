#include "GestorEfectos.h"

using namespace std;

GestorEfectos::GestorEfectos(QGraphicsScene *escenaDelJuego){
    escena = escenaDelJuego;
    capacidad = 40;   // max efectos
    efectos = new Efecto*[capacidad];
    for(int i = 0; i < capacidad; i++){
        efectos[i] = nullptr;
    }
}

GestorEfectos::~GestorEfectos(){
    vaciar();
    delete[] efectos;
    efectos = nullptr;
}

// crear efecto
void GestorEfectos::crear(TipoEfecto tipo, double centroX, double centroY){
    for(int i = 0; i < capacidad; i++){
        if(efectos[i] == nullptr){
            efectos[i] = new Efecto(tipo, centroX, centroY);
            // capas
            if(tipo == POLVO){
                efectos[i]->setZValue(2.5);
            } else if(tipo == CORRIENTE_DERECHA){
                efectos[i]->setZValue(1.5);
            } else if(tipo == CORRIENTE_IZQUIERDA){
                efectos[i]->setZValue(1.5);
            } else {
                efectos[i]->setZValue(4);
            }
            escena->addItem(efectos[i]);
            return;
        }
    }
}

// animar efectos
void GestorEfectos::actualizar(double segundosTranscurridos, double avance){
    for(int i = 0; i < capacidad; i++){
        if(efectos[i] != nullptr){
            efectos[i]->actualizar(segundosTranscurridos, avance);
            if(efectos[i]->termino()){
                destruir(i);
            }
        }
    }
}

void GestorEfectos::vaciar(){
    for(int i = 0; i < capacidad; i++){
        if(efectos[i] != nullptr){
            destruir(i);
        }
    }
}

void GestorEfectos::destruir(int indice){
    delete efectos[indice];
    efectos[indice] = nullptr;
}
