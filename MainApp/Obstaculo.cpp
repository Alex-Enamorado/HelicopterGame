#include "Obstaculo.h"
#include "Constantes.h"
#include <QRandomGenerator>

using namespace std;

const double velocidadDron = 120;

Obstaculo::Obstaculo(TipoObstaculo tipoDeObstaculo, double posicionX)
    : tipo(tipoDeObstaculo){
    if(tipo == TORRE){
        animacion.cargar(":/obstaculos/control_tower", 1, 1.0);
    } else if(tipo == CASA){
        animacion.cargar(":/obstaculos/ruined_house", 1, 1.0);
    } else {
        animacion.cargar(":/obstaculos/drone_hover", 2, 0.1);
        velocidadX = -60;
        velocidadY = velocidadDron;
    }
    setPixmap(animacion.frameActual());

    // Los estaticos van apoyados en el suelo; el dron aparece a una altura al azar
    if(tipo == DRON){
        int alturaInicial = QRandomGenerator::global()->bounded(altoHud + 10, 340);
        setPos(posicionX, alturaInicial);
    } else {
        setPos(posicionX, alturaSuelo - pixmap().height());
    }
}

void Obstaculo::actualizar(double segundosTranscurridos, double avance){
    // Todo el mundo se corre a la izquierda lo que avanzo el helicoptero
    setX(x() - avance + velocidadX * segundosTranscurridos);

    if(tipo != DRON){
        return;
    }

    // El dron sube y baja rebotando entre el techo y un poco arriba del suelo
    setY(y() + velocidadY * segundosTranscurridos);
    double limiteArriba = altoHud + 10;
    double limiteAbajo = alturaSuelo - pixmap().height() - 40;
    if(y() < limiteArriba){
        setY(limiteArriba);
        velocidadY = velocidadDron;
    }
    if(y() > limiteAbajo){
        setY(limiteAbajo);
        velocidadY = -velocidadDron;
    }

    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
}

bool Obstaculo::salioDePantalla() const{
    return x() + pixmap().width() < 0;
}

bool Obstaculo::esDestructible() const{
    return tipo == DRON;
}

// Solo se marca; Juego hace la explosion y lo libera en procesarDerribos()
void Obstaculo::derribar(bool porJugador){
    derribado = true;
    derribadoPorJugador = porJugador;
}

bool Obstaculo::estaDerribado() const{
    return derribado;
}

bool Obstaculo::fueDerribadoPorJugador() const{
    return derribadoPorJugador;
}
