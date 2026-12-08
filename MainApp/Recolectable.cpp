#include "Recolectable.h"
#include <cmath>

using namespace std;

Recolectable::Recolectable(TipoRecolectable tipoDeRecolectable, double centroX, double centroY){
    tipo = tipoDeRecolectable;
    // El bidon y la caja se ven a 1.5x; la moneda es mas pequena (1x)
    if(tipo == COMBUSTIBLE){
        animacion.cargar(":/recolectables/fuel_glint", 4, 0.12, true, false, 1.5);
    } else if(tipo == MUNICION){
        animacion.cargar(":/recolectables/ammo_glint", 4, 0.12, true, false, 1.5);
    } else {
        animacion.cargar(":/recolectables/coin_spin", 4, 0.1, true, false, 1);
    }
    setPixmap(animacion.frameActual());
    // setPos recibe la esquina de arriba a la izquierda: se resta la mitad del tamano para centrarla
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
    alturaBase = y();
}

// Se corre con el mundo y sube y baja 6 pixeles, para que se note que flota
void Recolectable::actualizar(double segundosTranscurridos, double avance){
    tiempoVida += segundosTranscurridos;
    // sin() va de -1 a 1 y se repite con el tiempo; por 6 queda entre -6 y 6 pixeles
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
