#include "Efecto.h"

using namespace std;

Efecto::Efecto(TipoEfecto tipoDeEfecto, double centroX, double centroY){
    if(tipoDeEfecto == EXPLOSION_GRANDE){
        animacion.cargar(":/efectos/explosion_large", 7, 0.07, false);
    } else if(tipoDeEfecto == EXPLOSION_PEQUENA){
        animacion.cargar(":/efectos/explosion_small", 5, 0.06, false);
    } else if(tipoDeEfecto == POLVO){
        animacion.cargar(":/efectos/dust_landing", 3, 0.09, false);
    } else if(tipoDeEfecto == HUMO){
        animacion.cargar(":/efectos/smoke_puff", 4, 0.12, false);
        velocidadY = -45;   // el humo sube
    } else {
        animacion.cargar(":/efectos/sparkle_collect", 4, 0.07, false);
    }
    setPixmap(animacion.frameActual());

    // El polvo se apoya en el suelo; los demas quedan centrados en el punto
    if(tipoDeEfecto == POLVO){
        setPos(centroX - pixmap().width() / 2.0, centroY - pixmap().height());
    } else {
        setPos(centroX - pixmap().width() / 2.0, centroY - pixmap().height() / 2.0);
    }
}

void Efecto::actualizar(double segundosTranscurridos, double avance){
    setPos(x() - avance, y() + velocidadY * segundosTranscurridos);
    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
}

bool Efecto::termino() const{
    return animacion.termino();
}
