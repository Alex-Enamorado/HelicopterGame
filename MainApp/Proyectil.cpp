#include "Proyectil.h"
#include "Constantes.h"
#include "Sprites.h"

using namespace std;

Proyectil::Proyectil(double centroX, double centroY, double velocidadHorizontal, double velocidadVertical, bool esEnemiga){
    velocidadX = velocidadHorizontal;
    velocidadY = velocidadVertical;
    // voltear
    animacion.cargar(":/proyectiles/bullet", 2, 0.05, true, esEnemiga);
    setPixmap(animacion.frameActual());
    // centrar
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
    // contorno rojo
    if(esEnemiga){
        animacion.prepararContornos();
        contorno = crearItemContorno(this);
        contorno->setPixmap(animacion.contornoActual());
    }
}

void Proyectil::actualizar(double segundosTranscurridos, double avance){
    double nuevaX = x() + velocidadX * segundosTranscurridos - avance;
    double nuevaY = y() + velocidadY * segundosTranscurridos;
    setPos(nuevaX, nuevaY);
    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
    if(contorno != nullptr){
        contorno->setPixmap(animacion.contornoActual());
    }
}

// fuera de pantalla
bool Proyectil::salioDePantalla() const{
    if(x() > anchoEscena){
        return true;   // derecha
    }
    if(x() + pixmap().width() < 0){
        return true;   // izquierda
    }
    if(y() + pixmap().height() < altoHud){
        return true;   // arriba
    }
    if(y() > alturaSuelo){
        return true;   // abajo
    }
    return false;
}
