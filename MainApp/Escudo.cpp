#include "Escudo.h"
#include "Constantes.h"

using namespace std;

// En el ultimo segundo y medio la burbuja parpadea para avisar que se va a apagar
const double avisoFinEscudo = 1.5;

// QGraphicsPixmapItem(helicoptero) lo crea como hijo del helicoptero
Escudo::Escudo(QGraphicsPixmapItem *helicoptero)
    : QGraphicsPixmapItem(helicoptero){
    animacionNormal.cargar(":/escudo/shield_idle", 4, 0.12);
    animacionAcabandose.cargar(":/escudo/shield_low", 2, 0.12);
    setPixmap(animacionNormal.frameActual());

    // La burbuja es mas grande que el helicoptero: se resta la mitad de cada tamano para centrarla
    double x = helicoptero->pixmap().width() / 2.0 - pixmap().width() / 2.0;
    double y = helicoptero->pixmap().height() / 2.0 - pixmap().height() / 2.0;
    setPos(x, y);
    hide();
}

// Se enciende y empieza a contar la recarga (desde que se activa)
void Escudo::activar(){
    tiempoActivo = duracionEscudo;
    tiempoRecarga = recargaEscudo;
    animacionNormal.reiniciar();
    setPixmap(animacionNormal.frameActual());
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

    // Normal mientras le queda tiempo; parpadeando en el ultimo segundo y medio
    if(tiempoActivo > avisoFinEscudo){
        animacionNormal.actualizar(segundosTranscurridos);
        setPixmap(animacionNormal.frameActual());
    } else {
        animacionAcabandose.actualizar(segundosTranscurridos);
        setPixmap(animacionAcabandose.frameActual());
    }
}

// Al empezar o terminar un nivel: apagado y listo para usar
void Escudo::apagar(){
    tiempoActivo = 0;
    tiempoRecarga = 0;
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
