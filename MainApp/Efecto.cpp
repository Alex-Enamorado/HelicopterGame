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
    } else if(tipoDeEfecto == CORRIENTE_DERECHA){
        // Corriente de aire que cruza la pantalla con el viento
        animacion.cargar(":/viento/wind_gust", 4, 0.18, false);
        velocidadX = 260;
    } else if(tipoDeEfecto == CORRIENTE_IZQUIERDA){
        // El sprite sopla a la derecha: se refleja para el viento hacia la izquierda
        animacion.cargar(":/viento/wind_gust", 4, 0.18, false, true);
        velocidadX = -260;
    } else {
        animacion.cargar(":/efectos/sparkle_collect", 4, 0.07, false);
    }
    setPixmap(animacion.frameActual());

    // Los efectos quedan centrados en el punto; el polvo, en cambio, se apoya en el suelo
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    if(tipoDeEfecto == POLVO){
        esquinaY = centroY - pixmap().height();
    }
    setPos(esquinaX, esquinaY);
}

void Efecto::actualizar(double segundosTranscurridos, double avance){
    double nuevaX = x() - avance + velocidadX * segundosTranscurridos;
    double nuevaY = y() + velocidadY * segundosTranscurridos;
    setPos(nuevaX, nuevaY);
    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
}

bool Efecto::termino() const{
    return animacion.termino();
}
