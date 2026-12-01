#include "Civil.h"
#include <QRandomGenerator>

using namespace std;

Civil::Civil(double posicionX, double posicionY){
    // Se escoge al azar si es hombre, mujer o nino
    int tipo = QRandomGenerator::global()->bounded(3);
    if(tipo == 0){
        animacionSaludar.cargar(":/rescate/man_wave", 2, 0.3);
    } else if(tipo == 1){
        animacionSaludar.cargar(":/rescate/woman_wave", 2, 0.3);
    } else {
        animacionSaludar.cargar(":/rescate/child_wave", 2, 0.3);
    }
    setPixmap(animacionSaludar.frameActual());
    setPos(posicionX, posicionY);
}

void Civil::actualizar(double segundosTranscurridos, double avance){
    setX(x() - avance);
    animacionSaludar.actualizar(segundosTranscurridos);
    setPixmap(animacionSaludar.frameActual());
}
