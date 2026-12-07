#include "Recolectable.h"
#include <cmath>

using namespace std;

Recolectable::Recolectable(TipoRecolectable tipoDeRecolectable, double centroX, double centroY)
    : tipo(tipoDeRecolectable){
    // El bidon y la caja se ven a 1.5x; la moneda es mas pequena (1x)
    if(tipo == COMBUSTIBLE){
        animacion.cargar(":/recolectables/fuel_glint", 4, 0.12, true, false, 1.5);
    } else if(tipo == MUNICION){
        animacion.cargar(":/recolectables/ammo_glint", 4, 0.12, true, false, 1.5);
    } else {
        animacion.cargar(":/recolectables/coin_spin", 4, 0.1, true, false, 1);
    }
    setPixmap(animacion.frameActual());
    setPos(centroX - pixmap().width() / 2.0, centroY - pixmap().height() / 2.0);
    alturaBase = y();
}

// Se corre con el mundo y sube y baja 6 pixeles con un seno, para que se note que flota
void Recolectable::actualizar(double segundosTranscurridos, double avance){
    tiempoVida += segundosTranscurridos;
    setPos(x() - avance, alturaBase + sin(tiempoVida * 4) * 6);
    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
}

bool Recolectable::salioDePantalla() const{
    return x() + pixmap().width() < 0;
}

TipoRecolectable Recolectable::getTipo() const{
    return tipo;
}
