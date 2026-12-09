#include "Escudo.h"
#include "Constantes.h"

using namespace std;

// parpadeo
const double avisoFinEscudo = 1.5;

// hijo del heli
Escudo::Escudo(QGraphicsPixmapItem *helicoptero)
    : QGraphicsPixmapItem(helicoptero){
    animacionNormal.cargar(":/escudo/shield_idle", 4, 0.12);
    animacionAcabandose.cargar(":/escudo/shield_low", 2, 0.12);
    setPixmap(animacionNormal.frameActual());

    // centrar
    double x = helicoptero->pixmap().width() / 2.0 - pixmap().width() / 2.0;
    double y = helicoptero->pixmap().height() / 2.0 - pixmap().height() / 2.0;
    setPos(x, y);
    hide();
}

// prender
void Escudo::activar(){
    tiempoActivo = duracionEscudo;
    tiempoRecarga = recargaEscudo;
    animacionNormal.reiniciar();
    setPixmap(animacionNormal.frameActual());
    show();
}

// cada cuadro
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

    // normal o parpadea
    if(tiempoActivo > avisoFinEscudo){
        animacionNormal.actualizar(segundosTranscurridos);
        setPixmap(animacionNormal.frameActual());
    } else {
        animacionAcabandose.actualizar(segundosTranscurridos);
        setPixmap(animacionAcabandose.frameActual());
    }
}

// apagar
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
