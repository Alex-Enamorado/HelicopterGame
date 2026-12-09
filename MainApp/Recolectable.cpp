#include "Recolectable.h"
#include <cmath>

using namespace std;

Recolectable::Recolectable(TipoRecolectable tipoDeRecolectable, double centroX, double centroY){
    tipo = tipoDeRecolectable;
    // tamano
    if(tipo == COMBUSTIBLE){
        animacion.cargar(":/recolectables/fuel_glint", 4, 0.12, true, false, 1.5);
    } else if(tipo == MUNICION){
        animacion.cargar(":/recolectables/ammo_glint", 4, 0.12, true, false, 1.5);
    } else {
        animacion.cargar(":/recolectables/coin_spin", 4, 0.1, true, false, 1);
    }
    setPixmap(animacion.frameActual());
    // centrar
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
    alturaBase = y();
}

// flotar
void Recolectable::actualizar(double segundosTranscurridos, double avance){
    tiempoVida += segundosTranscurridos;
    // seno
    double flotacion = sin(tiempoVida * 4) * 6;
    double nuevaX = x() - avance;
    setPos(nuevaX, alturaBase + flotacion);
    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
}

bool Recolectable::salioDePantalla() const{
    return x() + pixmap().width() < 0;
}

TipoRecolectable Recolectable::getTipo() const{
    return tipo;
}
