#include "GestorRecolectables.h"

using namespace std;

GestorRecolectables::GestorRecolectables(QGraphicsScene *escenaDelJuego){
    escena = escenaDelJuego;
    capacidad = 16;
    recolectables = new Recolectable*[capacidad];
    for(int i = 0; i < capacidad; i++){
        recolectables[i] = nullptr;
    }
}

GestorRecolectables::~GestorRecolectables(){
    vaciar();
    delete[] recolectables;
    recolectables = nullptr;
}

// Reserva uno nuevo con new en la primera casilla libre; si esta lleno, no aparece
void GestorRecolectables::crear(TipoRecolectable tipo, double centroX, double centroY){
    for(int i = 0; i < capacidad; i++){
        if(recolectables[i] == nullptr){
            recolectables[i] = new Recolectable(tipo, centroX, centroY);
            recolectables[i]->setZValue(2);
            escena->addItem(recolectables[i]);
            return;
        }
    }
}

// Los mueve con el mundo y libera los que salieron por la izquierda sin recogerse
void GestorRecolectables::actualizar(double segundosTranscurridos, double avance){
    for(int i = 0; i < capacidad; i++){
        if(recolectables[i] != nullptr){
            recolectables[i]->actualizar(segundosTranscurridos, avance);
            if(recolectables[i]->salioDePantalla()){
                destruir(i);
            }
        }
    }
}

// Si el helicoptero toca uno, devuelve su tipo en tipoRecogido y lo libera
bool GestorRecolectables::recoger(QGraphicsItem *helicoptero, TipoRecolectable &tipoRecogido){
    for(int i = 0; i < capacidad; i++){
        if(recolectables[i] == nullptr){
            continue;
        }
        if(helicoptero->collidesWithItem(recolectables[i])){
            tipoRecogido = recolectables[i]->getTipo();
            destruir(i);
            return true;
        }
    }
    return false;
}

void GestorRecolectables::vaciar(){
    for(int i = 0; i < capacidad; i++){
        if(recolectables[i] != nullptr){
            destruir(i);
        }
    }
}

// delete tambien lo quita de la escena; la casilla queda en nullptr para no dejar un puntero colgante
void GestorRecolectables::destruir(int indice){
    delete recolectables[indice];
    recolectables[indice] = nullptr;
}
