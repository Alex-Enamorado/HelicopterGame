#include "Escudo.h"
#include "Constantes.h"

using namespace std;

// En el ultimo segundo y medio la burbuja parpadea para avisar que se va a apagar
const double avisoFinEscudo = 1.5;

Escudo::Escudo(QGraphicsPixmapItem *helicoptero)
    : QGraphicsPixmapItem(helicoptero){
    duenio = helicoptero;
    animacionActivar.cargar(":/escudo/shield_activate", 4, 0.06, false);
    animacionNormal.cargar(":/escudo/shield_idle", 4, 0.12);
    animacionGolpe.cargar(":/escudo/shield_hit", 3, 0.06);
    animacionAcabandose.cargar(":/escudo/shield_low", 2, 0.12);
    animacionActual = &animacionNormal;
    setPixmap(animacionActual->frameActual());
    hide();
}

// Se enciende y empieza a contar la recarga (desde que se activa)
void Escudo::activar(){
    tiempoActivo = duracionEscudo;
    tiempoRecarga = recargaEscudo;
    tiempoGolpe = 0;
    animacionActivar.reiniciar();
    animacionActual = &animacionActivar;
    setPixmap(animacionActual->frameActual());
    centrar();
    show();
}

// Juego lo llama en cada cuadro mientras se juega
void Escudo::actualizar(double segundosTranscurridos){
    if(tiempoRecarga > 0){
        tiempoRecarga -= segundosTranscurridos;
        if(tiempoRecarga < 0){
            tiempoRecarga = 0;
        }
    }
    if(tiempoActivo <= 0){
        return;
    }

    tiempoActivo -= segundosTranscurridos;
    if(tiempoActivo <= 0){
        tiempoActivo = 0;
        hide();
        return;
    }
    if(tiempoGolpe > 0){
        tiempoGolpe -= segundosTranscurridos;
    }

    elegirAnimacion();
    animacionActual->actualizar(segundosTranscurridos);
    setPixmap(animacionActual->frameActual());
    centrar();
}

// Primero se abre la burbuja; despues se ve normal, golpeada o parpadeando al final
void Escudo::elegirAnimacion(){
    Animacion *siguiente = &animacionNormal;
    if(animacionActual == &animacionActivar && !animacionActivar.termino()){
        siguiente = &animacionActivar;
    } else if(tiempoGolpe > 0){
        siguiente = &animacionGolpe;
    } else if(tiempoActivo < avisoFinEscudo){
        siguiente = &animacionAcabandose;
    }
    if(siguiente != animacionActual){
        animacionActual = siguiente;
        animacionActual->reiniciar();
    }
}

// La burbuja es mas grande que el helicoptero: se resta la mitad de cada tamano para centrarla
void Escudo::centrar(){
    double x = duenio->pixmap().width() / 2.0 - pixmap().width() / 2.0;
    double y = duenio->pixmap().height() / 2.0 - pixmap().height() / 2.0;
    setPos(x, y);
}

// Algo choco contra la burbuja: se ve el golpe un momento
void Escudo::bloquearGolpe(){
    tiempoGolpe = 0.2;
}

// Al empezar o terminar un nivel: apagado y listo para usar
void Escudo::apagar(){
    tiempoActivo = 0;
    tiempoRecarga = 0;
    tiempoGolpe = 0;
    hide();
}

bool Escudo::estaActivo() const{
    return tiempoActivo > 0;
}

bool Escudo::estaListo() const{
    return tiempoRecarga <= 0;
}

double Escudo::getTiempoActivo() const{
    return tiempoActivo;
}

double Escudo::getTiempoRecarga() const{
    return tiempoRecarga;
}
