#include "Proyectil.h"
#include "Constantes.h"
#include "Sprites.h"

using namespace std;

Proyectil::Proyectil(double centroX, double centroY, double velocidadHorizontal, double velocidadVertical, bool esEnemiga){
    velocidadX = velocidadHorizontal;
    velocidadY = velocidadVertical;
    // La bala enemiga usa el mismo sprite reflejado, para que apunte a la izquierda
    animacion.cargar(":/proyectiles/bullet", 2, 0.05, true, esEnemiga);
    setPixmap(animacion.frameActual());
    // setPos recibe la esquina de arriba a la izquierda: se resta la mitad del tamano para centrarla
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
    // Las balas enemigas hacen dano: llevan contorno rojo. Las del jugador no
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

// Sale por cualquier lado de la zona de juego
bool Proyectil::salioDePantalla() const{
    if(x() > anchoEscena){
        return true;   // por la derecha
    }
    if(x() + pixmap().width() < 0){
        return true;   // por la izquierda
    }
    if(y() + pixmap().height() < altoHud){
        return true;   // por arriba
    }
    if(y() > alturaSuelo){
        return true;   // por abajo
    }
    return false;
}
