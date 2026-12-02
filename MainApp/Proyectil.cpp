#include "Proyectil.h"
#include "Constantes.h"

using namespace std;

Proyectil::Proyectil(double centroX, double centroY, double velocidadHorizontal, double velocidadVertical, bool esEnemiga)
    : velocidadX(velocidadHorizontal), velocidadY(velocidadVertical){
    // La bala enemiga usa el mismo sprite reflejado, para que apunte a la izquierda
    animacion.cargar(":/proyectiles/bullet", 2, 0.05, true, esEnemiga);
    setPixmap(animacion.frameActual());
    // La posicion indica el centro de la bala
    setPos(centroX - pixmap().width() / 2.0, centroY - pixmap().height() / 2.0);
}

void Proyectil::actualizar(double segundosTranscurridos, double avance){
    setPos(x() + velocidadX * segundosTranscurridos - avance, y() + velocidadY * segundosTranscurridos);
    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
}

// Sale por cualquier lado de la zona de juego
bool Proyectil::salioDePantalla() const{
    bool porLosLados = x() > anchoEscena || x() + pixmap().width() < 0;
    bool porArribaOAbajo = y() + pixmap().height() < altoHud || y() > alturaSuelo;
    return porLosLados || porArribaOAbajo;
}
