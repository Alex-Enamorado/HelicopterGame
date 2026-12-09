#include "Misil.h"
#include "Constantes.h"
#include "Sprites.h"
#include <cmath>

using namespace std;

const double rapidezMisil = 300;            // en px/s
const double giroMisil = 260;               // giro
const double velocidadVerticalMaxima = 160;
const double pi = 3.14159265358979;

Misil::Misil(double centroX, double centroY){
    // voltear
    animacion.cargar(":/misiles/missile", 2, 0.06, true, true);
    setPixmap(animacion.frameActual());
    setTransformOriginPoint(pixmap().width() / 2.0, pixmap().height() / 2.0);
    // centrar
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
    // contorno rojo
    animacion.prepararContornos();
    contorno = crearItemContorno(this);
    contorno->setPixmap(animacion.contornoActual());
}

void Misil::actualizar(double segundosTranscurridos, double avance, double objetivoX, double objetivoY){
    if(estado != VOLANDO){
        return;
    }

    // seguir objetivo
    double centroY = y() + pixmap().height() / 2.0;
    if(x() > objetivoX){
        if(objetivoY > centroY){
            velocidadY += giroMisil * segundosTranscurridos;
        } else {
            velocidadY -= giroMisil * segundosTranscurridos;
        }
    }
    if(velocidadY > velocidadVerticalMaxima){
        velocidadY = velocidadVerticalMaxima;
    }
    if(velocidadY < -velocidadVerticalMaxima){
        velocidadY = -velocidadVerticalMaxima;
    }

    // mover
    double nuevaX = x() - rapidezMisil * segundosTranscurridos - avance;
    double nuevaY = y() + velocidadY * segundosTranscurridos;
    setPos(nuevaX, nuevaY);

    // inclinar
    double anguloEnRadianes = atan2(velocidadY, rapidezMisil);
    double anguloEnGrados = anguloEnRadianes * 180.0 / pi;
    setRotation(-anguloEnGrados);

    // choca suelo
    if(y() + pixmap().height() > alturaSuelo){
        derribar(false);
    }

    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
    contorno->setPixmap(animacion.contornoActual());
}

bool Misil::salioDePantalla() const{
    return x() + pixmap().width() < 0;
}

// derribar
void Misil::derribar(bool porJugador){
    estado = DERRIBADO;
    derribadoPorJugador = porJugador;
}

// terminar
void Misil::terminar(){
    estado = TERMINADO;
    hide();
}

EstadoMisil Misil::getEstado() const{
    return estado;
}

bool Misil::fueDerribadoPorJugador() const{
    return derribadoPorJugador;
}
