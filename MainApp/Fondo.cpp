#include "Fondo.h"
#include "Sprites.h"
#include "Constantes.h"

using namespace std;

Fondo::Fondo(QGraphicsScene *escena){
    primeraParte = escena->addPixmap(QPixmap());
    segundaParte = escena->addPixmap(QPixmap());
    primeraParte->setZValue(0);
    segundaParte->setZValue(0);
}

void Fondo::cargar(const QString &rutaImagen){
    QPixmap imagen = cargarSprite(rutaImagen);
    primeraParte->setPixmap(imagen);
    segundaParte->setPixmap(imagen);
    anchoImagen = imagen.width();
    posicionX = 0;
    acomodarPartes();
}

// Mueve el fondo hacia la izquierda la distancia que avanzo el helicoptero
void Fondo::desplazar(double distancia){
    posicionX -= distancia;

    // Cuando la primera copia sale completa por la izquierda, vuelve a empezar
    if(posicionX <= -anchoImagen){
        posicionX += anchoImagen;
    }
    acomodarPartes();
}

// La segunda copia siempre va pegada a la derecha de la primera
void Fondo::acomodarPartes(){
    primeraParte->setPos(posicionX, altoHud);
    segundaParte->setPos(posicionX + anchoImagen, altoHud);
}
