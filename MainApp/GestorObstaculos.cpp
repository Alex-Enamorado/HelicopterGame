#include "GestorObstaculos.h"
#include "Constantes.h"
#include <QRandomGenerator>

using namespace std;

GestorObstaculos::GestorObstaculos(QGraphicsScene *escenaDelJuego){
    escena = escenaDelJuego;
    capacidad = 12;
    obstaculos = new Obstaculo*[capacidad];
    for(int i = 0; i < capacidad; i++){
        obstaculos[i] = nullptr;
    }
}

GestorObstaculos::~GestorObstaculos(){
    vaciar();
    delete[] obstaculos;
    obstaculos = nullptr;
}

// nuevo obstaculo
void GestorObstaculos::crearObstaculo(int probabilidadDron, int probabilidadHeli, int tema){
    int espacioLibre = buscarEspacioLibre();
    if(espacioLibre == -1){
        return;
    }

    // tipo random
    TipoObstaculo tipo = CASA;
    int sorteo = QRandomGenerator::global()->bounded(100);
    if(sorteo < probabilidadDron){
        tipo = DRON;
    } else if(sorteo < probabilidadDron + probabilidadHeli){
        tipo = HELI_ENEMIGO;
    } else if(QRandomGenerator::global()->bounded(2) == 0){
        tipo = TORRE;
    }

    obstaculos[espacioLibre] = new Obstaculo(tipo, anchoEscena + 20, tema);
    obstaculos[espacioLibre]->setZValue(2);
    escena->addItem(obstaculos[espacioLibre]);
}

// granada
void GestorObstaculos::crearRafaga(double centroX, double centroY){
    int espacioLibre = buscarEspacioLibre();
    if(espacioLibre == -1){
        return;
    }
    obstaculos[espacioLibre] = new Obstaculo(RAFAGA, 0, 0);
    obstaculos[espacioLibre]->apuntar(centroX, centroY);
    obstaculos[espacioLibre]->setZValue(4);
    escena->addItem(obstaculos[espacioLibre]);
}

// mover obstaculos
void GestorObstaculos::actualizar(double segundosTranscurridos, double avance){
    for(int i = 0; i < capacidad; i++){
        if(obstaculos[i] != nullptr){
            obstaculos[i]->actualizar(segundosTranscurridos, avance);
            if(obstaculos[i]->salioDePantalla()){
                destruir(i);
            } else if(obstaculos[i]->termino()){
                destruir(i);
            }
        }
    }
}

// borrar
void GestorObstaculos::destruir(int indice){
    if(indice < 0){
        return;
    }
    if(indice >= capacidad){
        return;
    }
    delete obstaculos[indice];
    obstaculos[indice] = nullptr;
}

void GestorObstaculos::vaciar(){
    for(int i = 0; i < capacidad; i++){
        if(obstaculos[i] != nullptr){
            destruir(i);
        }
    }
}

int GestorObstaculos::getCapacidad() const{
    return capacidad;
}

Obstaculo *GestorObstaculos::getObstaculo(int indice) const{
    if(indice < 0){
        return nullptr;
    }
    if(indice >= capacidad){
        return nullptr;
    }
    return obstaculos[indice];
}

// casilla libre
int GestorObstaculos::buscarEspacioLibre() const{
    for(int i = 0; i < capacidad; i++){
        if(obstaculos[i] == nullptr){
            return i;
        }
    }
    return -1;
}
