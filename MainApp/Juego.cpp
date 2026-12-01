#include "Juego.h"
#include "Constantes.h"
#include <QRandomGenerator>

using namespace std;

Juego::Juego(QObject *objetoPadre)
    : QGraphicsScene(0, 0, anchoEscena, altoEscena, objetoPadre), fondo(this), gestorObstaculos(this){
    // Casi todo se mueve en cada cuadro, asi que no conviene que la escena indexe los items
    setItemIndexMethod(QGraphicsScene::NoIndex);
    // Color de la franja de arriba, donde va el HUD
    setBackgroundBrush(QColor(16, 24, 56));

    fondo.cargar(":/fondos/map1_city.png");

    // La escena se encarga de borrar el helicoptero cuando se destruye
    helicoptero = new Helicoptero();
    helicoptero->setPos(150, 250);
    helicoptero->setZValue(3);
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
    double segundosTranscurridos = relojEntreCuadros.restart() / 1000.0;
    // Si la ventana se congela un momento, se evita un salto muy grande
    if(segundosTranscurridos > 0.05){
        segundosTranscurridos = 0.05;
    }

    helicoptero->actualizar(segundosTranscurridos);
    revisarLimites();

    double avance = moverCamara();
    fondo.desplazar(avance);
    gestorObstaculos.actualizar(segundosTranscurridos, avance);
    generarElementos(avance);
}

// Cada cierta distancia recorrida aparece un obstaculo nuevo por la derecha
void Juego::generarElementos(double avance){
    distanciaParaSiguiente -= avance;
    if(distanciaParaSiguiente > 0){
        return;
    }

    gestorObstaculos.crearObstaculo(30);
    distanciaParaSiguiente = QRandomGenerator::global()->bounded(450, 700);
}

// El techo es la franja del HUD y el suelo es la calle del fondo
void Juego::revisarLimites(){
    if(helicoptero->y() < altoHud){
        helicoptero->tocarTecho(altoHud);
    }
    if(helicoptero->y() + helicoptero->pixmap().height() > alturaSuelo){
        helicoptero->aterrizar(alturaSuelo);
    }
}

// Si el helicoptero pasa el limite de la camara, se queda ahi y avanza el mundo.
// Devuelve cuantos pixeles se movio el mundo en este cuadro.
double Juego::moverCamara(){
    double avance = 0;
    if(helicoptero->x() > limiteCamara){
        avance = helicoptero->x() - limiteCamara;
        helicoptero->setX(limiteCamara);
    }
    return avance;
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
