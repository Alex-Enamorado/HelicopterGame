#include "PuntoRescate.h"
#include "Sprites.h"
#include "Constantes.h"

using namespace std;

PuntoRescate::PuntoRescate(QGraphicsScene *escena, double posicionX, int cantidadCiviles){
    helipad = new QGraphicsPixmapItem(cargarSprite(":/rescate/helipad_00.png"));
    helipad->setPos(posicionX, alturaSuelo - helipad->pixmap().height());
    helipad->setZValue(1);
    escena->addItem(helipad);

    // fila civiles
    double inicioFila = posicionX + helipad->pixmap().width() + 8;
    for(int i = 0; i < cantidadCiviles; i++){
        Civil *civil = new Civil(inicioFila + i * 44, 0);
        civil->setY(alturaSuelo - civil->pixmap().height());
        civil->setZValue(1);
        escena->addItem(civil);
        civilesEsperando.encolar(civil);
    }
}

// destructor
PuntoRescate::~PuntoRescate(){
    delete helipad;
    helipad = nullptr;
}

void PuntoRescate::actualizar(double segundosTranscurridos, double avance){
    helipad->setX(helipad->x() - avance);
    civilesEsperando.actualizarCiviles(segundosTranscurridos, avance);
}

// sobre helipad
bool PuntoRescate::estaSobreHelipad(QGraphicsPixmapItem *helicoptero) const{
    double centroHelicoptero = helicoptero->x() + helicoptero->pixmap().width() / 2.0;
    double bordeIzquierdo = helipad->x();
    double bordeDerecho = helipad->x() + helipad->pixmap().width();
    if(centroHelicoptero < bordeIzquierdo){
        return false;
    }
    if(centroHelicoptero > bordeDerecho){
        return false;
    }
    return true;
}

double PuntoRescate::getAlturaHelipad() const{
    return helipad->y() + 4;
}

// ya paso
bool PuntoRescate::salioDePantalla() const{
    return helipad->x() + 360 < 0;
}

bool PuntoRescate::tieneCiviles() const{
    return !civilesEsperando.estaVacia();
}

// subir civil
void PuntoRescate::subirCivil(){
    Civil *civil = civilesEsperando.desencolar();
    delete civil;
}
