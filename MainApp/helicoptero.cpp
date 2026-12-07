#include "Helicoptero.h"
#include <QPixmap>
#include <QGraphicsScene>
#include <algorithm>

using namespace std;

Helicoptero::Helicoptero(){
    cargarSkin(":/helicoptero");
}

// Carga los frames de una skin; todas las skins tienen las mismas animaciones y tamanos
void Helicoptero::cargarSkin(const QString &carpeta){
    animacionQuieto.cargar(carpeta + "/idle", 4, 0.06);
    animacionAvanzar.cargar(carpeta + "/forward", 4, 0.06);
    animacionFrenar.cargar(carpeta + "/brake", 4, 0.06);
    animacionSubir.cargar(carpeta + "/climb", 2, 0.06);
    animacionBajar.cargar(carpeta + "/descend", 2, 0.06);
    animacionDanado.cargar(carpeta + "/damaged", 4, 0.06);
    animacionChoque.cargar(carpeta + "/crash", 6, 0.12, false);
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

    destruido = false;
    sinCombustible = false;
    tiempoInvulnerable = 0;
    setOpacity(1.0);

    animacionActual = &animacionQuieto;
    animacionActual->reiniciar();
    setPixmap(animacionActual->frameActual());
}

void Helicoptero::actualizar(double segundosTranscurridos){
    // Destruido ya no responde a las teclas, solo cae por la gravedad
    if(destruido){
        impulsoActivo = false;
        abajoActivo = false;
        izquierdaActiva = false;
        derechaActiva = false;
    }

    // aterrizar() lo marca como apoyado; si en este cuadro no vuelve a tocar el suelo, ya no lo esta
    bool estabaApoyado = apoyado;
    apoyado = false;

    double aceleracionY = gravedad + vientoY;

    if(impulsoActivo && !sinCombustible){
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
    double corrienteDeViento = vientoX;
    if(estabaApoyado){
        corrienteDeViento = 0;
    }
    setX(x() + (velocidadX + corrienteDeViento) * segundosTranscurridos);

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

    // Despues de un golpe queda unos segundos sin recibir dano y se ve transparente
    if(tiempoInvulnerable > 0){
        tiempoInvulnerable -= segundosTranscurridos;
        setOpacity(0.6);
    } else {
        setOpacity(1.0);
    }

    elegirAnimacion();
    animacionActual->actualizar(segundosTranscurridos);
    setPixmap(animacionActual->frameActual());
    // Los frames del choque son mas altos, por eso se recalcula el centro de giro
    setTransformOriginPoint(pixmap().width() / 2.0, pixmap().height() / 2.0);
}

// Al chocar sale empujado hacia atras y queda invulnerable un momento
void Helicoptero::recibirGolpe(){
    tiempoInvulnerable = 1.5;
    velocidadX = -250;
}

void Helicoptero::destruir(){
    destruido = true;
    tiempoInvulnerable = 0;
}

bool Helicoptero::esInvulnerable() const{
    return tiempoInvulnerable > 0;
}

bool Helicoptero::estaDestruido() const{
    return destruido;
}

double Helicoptero::getVelocidadY() const{
    return velocidadY;
}

double Helicoptero::getVelocidadX() const{
    return velocidadX;
}

// Escoge la animacion segun las teclas y la velocidad
void Helicoptero::elegirAnimacion(){
    Animacion *nuevaAnimacion = &animacionQuieto;

    if(destruido){
        nuevaAnimacion = &animacionChoque;
    } else if(tiempoInvulnerable > 0){
        nuevaAnimacion = &animacionDanado;
    } else if(derechaActiva && !izquierdaActiva){
        nuevaAnimacion = &animacionAvanzar;
    } else if(izquierdaActiva && !derechaActiva){
        nuevaAnimacion = &animacionFrenar;
    } else if(impulsoActivo && !sinCombustible){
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
    apoyado = true;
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

void Helicoptero::setSinCombustible(bool estaVacio){
    sinCombustible = estaVacio;
}

bool Helicoptero::estaSinCombustible() const{
    return sinCombustible;
}

// Solo gasta combustible extra si de verdad esta empujando hacia arriba
bool Helicoptero::estaEmpujando() const{
    return impulsoActivo && !sinCombustible && !destruido;
}

void Helicoptero::setViento(double vientoHorizontal, double vientoVertical){
    vientoX = vientoHorizontal;
    vientoY = vientoVertical;
}

