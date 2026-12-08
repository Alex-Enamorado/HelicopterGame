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

// Reserva un obstaculo nuevo con new y lo pone a la derecha, fuera de la pantalla
void GestorObstaculos::crearObstaculo(int probabilidadDron, int probabilidadHeli, int tema){
    int espacioLibre = buscarEspacioLibre();
    if(espacioLibre == -1){
        return;
    }

    // Un solo sorteo de 0 a 99: primero el porcentaje de drones, despues el de helicopteros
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

// La artilleria tambien usa una casilla del arreglo; si esta lleno, ese disparo no aparece.
// La granada sale del suelo debajo del punto (centroX, centroY) y explota al llegar ahi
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

// Mueve los obstaculos y libera los que ya salieron por la izquierda o ya terminaron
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

// delete tambien lo quita de la escena; la casilla queda en nullptr para no dejar un puntero colgante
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

// Devuelve la primera casilla vacia, o -1 si el arreglo esta lleno
int GestorObstaculos::buscarEspacioLibre() const{
    for(int i = 0; i < capacidad; i++){
        if(obstaculos[i] == nullptr){
            return i;
        }
    }
    return -1;
}
