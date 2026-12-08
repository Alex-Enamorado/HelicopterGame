#include "Misil.h"
#include "Constantes.h"
#include "Sprites.h"
#include <cmath>

using namespace std;

const double rapidezMisil = 300;            // px/s hacia la izquierda
const double giroMisil = 260;               // px/s2: que tan rapido corrige su altura
const double velocidadVerticalMaxima = 160;
const double pi = 3.14159265358979;

Misil::Misil(double centroX, double centroY){
    // El sprite mira a la derecha; se refleja para que vuele hacia la izquierda
    animacion.cargar(":/misiles/missile", 2, 0.06, true, true);
    setPixmap(animacion.frameActual());
    setTransformOriginPoint(pixmap().width() / 2.0, pixmap().height() / 2.0);
    // setPos recibe la esquina de arriba a la izquierda: se resta la mitad del tamano para centrarla
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
    // Hace dano al chocar: lleva contorno rojo, que gira con el misil porque es su hijo
    animacion.prepararContornos();
    contorno = crearItemContorno(this);
    contorno->setPixmap(animacion.contornoActual());
}

void Misil::actualizar(double segundosTranscurridos, double avance, double objetivoX, double objetivoY){
    if(estado != VOLANDO){
        return;
    }

    // Mientras el helicoptero esta delante, el misil acelera hacia su altura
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

    // Va hacia la izquierda con su rapidez y ademas se corre lo que avanzo el mundo
    double nuevaX = x() - rapidezMisil * segundosTranscurridos - avance;
    double nuevaY = y() + velocidadY * segundosTranscurridos;
    setPos(nuevaX, nuevaY);

    // Se inclina hacia donde va: atan2 da el angulo en radianes y se pasa a grados.
    // El angulo es negativo porque la imagen mira a la izquierda
    double anguloEnRadianes = atan2(velocidadY, rapidezMisil);
    double anguloEnGrados = anguloEnRadianes * 180.0 / pi;
    setRotation(-anguloEnGrados);

    // Si baja hasta el suelo, explota ahi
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

// Queda marcado para que Juego haga la explosion
void Misil::derribar(bool porJugador){
    estado = DERRIBADO;
    derribadoPorJugador = porJugador;
}

// Ya exploto o se fue: se esconde y espera a salir por el frente de la cola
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
