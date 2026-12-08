#include "GestorEfectos.h"

using namespace std;

GestorEfectos::GestorEfectos(QGraphicsScene *escenaDelJuego){
    escena = escenaDelJuego;
    capacidad = 40;   // alcanza para explosiones, humo, corrientes y la estela de las granadas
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

// Si no hay casilla libre el efecto simplemente no se muestra (es solo visual)
void GestorEfectos::crear(TipoEfecto tipo, double centroX, double centroY){
    for(int i = 0; i < capacidad; i++){
        if(efectos[i] == nullptr){
            efectos[i] = new Efecto(tipo, centroX, centroY);
            // El polvo queda debajo del helicoptero y las corrientes detras de todo lo que vuela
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

// Avanza la animacion de cada efecto y libera los que ya terminaron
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
