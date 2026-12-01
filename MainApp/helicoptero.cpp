#include "Helicoptero.h"
#include <QPixmap>
#include <QGraphicsScene>
#include <algorithm>

using namespace std;

Helicoptero::Helicoptero(){
    animacionQuieto.cargar(":/helicoptero/idle", 4, 0.06);
    animacionAvanzar.cargar(":/helicoptero/forward", 4, 0.06);
    animacionFrenar.cargar(":/helicoptero/brake", 4, 0.06);
    animacionSubir.cargar(":/helicoptero/climb", 2, 0.06);
    animacionBajar.cargar(":/helicoptero/descend", 2, 0.06);
    animacionActual = &animacionQuieto;
    setPixmap(animacionActual->frameActual());

    setTransformOriginPoint(
        pixmap().width() / 2.0,
        pixmap().height() / 2.0
    );
}



// Lo deja quieto en la posicion indicada, como al empezar una partida
void Helicoptero::reiniciar(double posicionX, double posicionY){
    setPos(posicionX, posicionY);
    velocidadX = 0;
    velocidadY = 0;
    rotacionActual = 0;
    setRotation(0);

    impulsoActivo = false;
    abajoActivo = false;
    izquierdaActiva = false;
    derechaActiva = false;

    animacionActual = &animacionQuieto;
    animacionActual->reiniciar();
    setPixmap(animacionActual->frameActual());
}

void Helicoptero::actualizar(double segundosTranscurridos){
    double aceleracionY = gravedad;

    if(impulsoActivo){
        aceleracionY -= empuje;
    }

    if(abajoActivo){
        aceleracionY += gravedad;
    }

    velocidadY += aceleracionY * segundosTranscurridos;

    if(velocidadY > velocidadMaximaY){
        velocidadY = velocidadMaximaY;
    }

    if(velocidadY < -velocidadMaximaY){
        velocidadY = -velocidadMaximaY;
    }

    setY(y() + velocidadY * segundosTranscurridos);

    if(izquierdaActiva && !derechaActiva){
        velocidadX -= aceleracionX * segundosTranscurridos;
    } else if(derechaActiva && !izquierdaActiva){
        velocidadX += aceleracionX * segundosTranscurridos;
    } else{
        if(velocidadX > 0){
            velocidadX -= friccion * segundosTranscurridos;
            if(velocidadX < 0){
                velocidadX = 0;
            }
        } else if(velocidadX < 0){
            velocidadX += friccion * segundosTranscurridos;
            if (velocidadX > 0) {
                velocidadX = 0;
            }
        }
    }


    if(velocidadX > velocidadMaximaX){
        velocidadX = velocidadMaximaX;
    }

    if(velocidadX < -velocidadMaximaX){
        velocidadX = -velocidadMaximaX;
    }
    setX(x() + velocidadX * segundosTranscurridos);

    double anguloObjetivo = velocidadY / 25.0;

    anguloObjetivo = clamp(
        anguloObjetivo,
        -rotacionMaxima,
        rotacionMaxima
    );

    rotacionActual += (anguloObjetivo - rotacionActual) * min(1.0, 5.0 * segundosTranscurridos);
    setRotation(rotacionActual);

    if(scene() != nullptr){
        double anchoDeLaEscena = scene()->sceneRect().width();
        if(x() < 0){
            setX(0);
            velocidadX = 0;
        }

        if(x() + pixmap().width() > anchoDeLaEscena){
            setX(anchoDeLaEscena - pixmap().width());
            velocidadX = 0;
        }
    }

    elegirAnimacion();
    animacionActual->actualizar(segundosTranscurridos);
    setPixmap(animacionActual->frameActual());
}

// Escoge la animacion segun las teclas y la velocidad
void Helicoptero::elegirAnimacion(){
    Animacion *nuevaAnimacion = &animacionQuieto;

    if(derechaActiva && !izquierdaActiva){
        nuevaAnimacion = &animacionAvanzar;
    } else if(izquierdaActiva && !derechaActiva){
        nuevaAnimacion = &animacionFrenar;
    } else if(impulsoActivo){
        nuevaAnimacion = &animacionSubir;
    } else if(velocidadY > 150){
        nuevaAnimacion = &animacionBajar;
    }

    if(nuevaAnimacion != animacionActual){
        animacionActual = nuevaAnimacion;
        animacionActual->reiniciar();
    }
}


void Helicoptero::aterrizar(double alturaDelSuelo){
    setY(alturaDelSuelo - pixmap().height());
    velocidadY = 0;
}

// No deja que suba mas alla del techo
void Helicoptero::tocarTecho(double alturaDelTecho){
    setY(alturaDelTecho);
    if(velocidadY < 0){
        velocidadY = 0;
    }
}

void Helicoptero::setImpulso(bool estaActivo){
    impulsoActivo = estaActivo;
}

void Helicoptero::setAbajo(bool estaActivo){
    abajoActivo = estaActivo;
}

void Helicoptero::setIzquierda(bool estaActivo){
    izquierdaActiva = estaActivo;
}

void Helicoptero::setDerecha(bool estaActivo){
    derechaActiva = estaActivo;
}

