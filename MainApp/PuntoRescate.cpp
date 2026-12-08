#include "PuntoRescate.h"
#include "Sprites.h"
#include "Constantes.h"

using namespace std;

PuntoRescate::PuntoRescate(QGraphicsScene *escena, double posicionX, int cantidadCiviles){
    helipad = new QGraphicsPixmapItem(cargarSprite(":/rescate/helipad_00.png"));
    helipad->setPos(posicionX, alturaSuelo - helipad->pixmap().height());
    helipad->setZValue(1);
    escena->addItem(helipad);

    // Los civiles se forman a la derecha del helipad, en el orden en que van a subir
    double inicioFila = posicionX + helipad->pixmap().width() + 8;
    for(int i = 0; i < cantidadCiviles; i++){
        Civil *civil = new Civil(inicioFila + i * 44, 0);
        civil->setY(alturaSuelo - civil->pixmap().height());
        civil->setZValue(1);
        escena->addItem(civil);
        civilesEsperando.encolar(civil);
    }
}

// La cola borra a los civiles que queden en su propio destructor
PuntoRescate::~PuntoRescate(){
    delete helipad;
    helipad = nullptr;
}

void PuntoRescate::actualizar(double segundosTranscurridos, double avance){
    helipad->setX(helipad->x() - avance);
    civilesEsperando.actualizarCiviles(segundosTranscurridos, avance);
}

// Esta encima si el centro del helicoptero queda entre los bordes del helipad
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

// Se considera fuera cuando el helipad y la fila de civiles ya pasaron por la izquierda
bool PuntoRescate::salioDePantalla() const{
    return helipad->x() + 360 < 0;
}

bool PuntoRescate::tieneCiviles() const{
    return !civilesEsperando.estaVacia();
}

// Sube al helicoptero el civil que esta al frente de la cola
void PuntoRescate::subirCivil(){
    Civil *civil = civilesEsperando.desencolar();
    delete civil;
}
