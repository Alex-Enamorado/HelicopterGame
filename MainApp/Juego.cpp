#include "Juego.h"
#include <QPixmap>

using namespace std;

Juego::Juego(QObject *objetoPadre)
    : QGraphicsScene(0, 0, 1024, 600, objetoPadre){
    QPixmap imagenFondo(":/img/fondo.png");
    QGraphicsPixmapItem *itemImagenFondo = addPixmap(imagenFondo.scaled(1024, 600));
    itemImagenFondo->setZValue(0);

    // La escena se encarga de borrar el helicoptero cuando se destruye
    helicoptero = new Helicoptero();
    helicoptero->setPos(150, 250);
    helicoptero->setZValue(1);
    addItem(helicoptero);

    connect(&temporizadorJuego, &QTimer::timeout, this, &Juego::actualizarCuadro);
}

void Juego::iniciar(){
    relojEntreCuadros.start();
    temporizadorJuego.start(16);
}

void Juego::detener(){
    temporizadorJuego.stop();
}

// Se ejecuta cada 16 ms aproximadamente
void Juego::actualizarCuadro(){
    const double alturaDelSuelo = 540;
    double segundosTranscurridos = relojEntreCuadros.restart() / 1000.0;
    helicoptero->actualizar(segundosTranscurridos);
    if(helicoptero->y() + helicoptero->pixmap().height() > alturaDelSuelo){
        helicoptero->aterrizar(alturaDelSuelo);
    }
}

void Juego::procesarTecla(int codigoTecla, bool estaPresionada){
    switch(codigoTecla){
        case Qt::Key_Space: {
            teclaEspacioPresionada = estaPresionada;
            helicoptero->setImpulso(teclaEspacioPresionada || teclaFlechaArribaPresionada);
            break;
        }
        case Qt::Key_Up: {
            teclaFlechaArribaPresionada = estaPresionada;
            helicoptero->setImpulso(teclaEspacioPresionada || teclaFlechaArribaPresionada);
            break;
        }
        case Qt::Key_Down: {
            helicoptero->setAbajo(estaPresionada);
            break;
        }
        case Qt::Key_Left: {
            helicoptero->setIzquierda(estaPresionada);
            break;
        }
        case Qt::Key_Right: {
            helicoptero->setDerecha(estaPresionada);
            break;
        }
    }
}

// Apaga todas las teclas, por ejemplo cuando la ventana pierde el foco
void Juego::soltarTeclas(){
    teclaEspacioPresionada = false;
    teclaFlechaArribaPresionada = false;
    helicoptero->setImpulso(false);
    helicoptero->setAbajo(false);
    helicoptero->setIzquierda(false);
    helicoptero->setDerecha(false);
}
