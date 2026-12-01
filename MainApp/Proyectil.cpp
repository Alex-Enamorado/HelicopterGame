#include "Proyectil.h"
#include "Constantes.h"

using namespace std;

Proyectil::Proyectil(double posicionX, double posicionY){
    animacion.cargar(":/proyectiles/bullet", 2, 0.05);
    setPixmap(animacion.frameActual());
    // La posicion indica el centro de la bala
    setPos(posicionX, posicionY - pixmap().height() / 2.0);
}

void Proyectil::actualizar(double segundosTranscurridos, double avance){
    setX(x() + velocidadX * segundosTranscurridos - avance);
    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
}

bool Proyectil::salioDePantalla() const{
    return x() > anchoEscena;
}
