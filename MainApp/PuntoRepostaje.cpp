#include "PuntoRepostaje.h"
#include "Sprites.h"
#include "Constantes.h"

using namespace std;

PuntoRepostaje::PuntoRepostaje(QGraphicsScene *escena, double posicionX){
    plataforma = new QGraphicsPixmapItem(cargarSprite(":/rescate/helipad_00.png"));
    plataforma->setPos(posicionX, alturaSuelo - plataforma->pixmap().height());
    plataforma->setZValue(1);
    escena->addItem(plataforma);

    // Los tanques son solo decoracion: van a la derecha y no chocan
    tanques = new QGraphicsPixmapItem(cargarSprite(":/rescate/fuel_tanks_00.png"));
    tanques->setPos(posicionX + plataforma->pixmap().width() + 8, alturaSuelo - tanques->pixmap().height());
    tanques->setZValue(1);
    escena->addItem(tanques);
}

// Borrar un item tambien lo saca de la escena
PuntoRepostaje::~PuntoRepostaje(){
    delete plataforma;
    plataforma = nullptr;
    delete tanques;
    tanques = nullptr;
}

void PuntoRepostaje::actualizar(double avance){
    plataforma->setX(plataforma->x() - avance);
    tanques->setX(tanques->x() - avance);
}

// Igual que el helipad: el centro del helicoptero tiene que quedar entre los bordes
bool PuntoRepostaje::estaSobrePlataforma(QGraphicsPixmapItem *helicoptero) const{
    double centroHelicoptero = helicoptero->x() + helicoptero->pixmap().width() / 2.0;
    double bordeIzquierdo = plataforma->x();
    double bordeDerecho = plataforma->x() + plataforma->pixmap().width();
    return centroHelicoptero >= bordeIzquierdo && centroHelicoptero <= bordeDerecho;
}

double PuntoRepostaje::getAlturaPlataforma() const{
    return plataforma->y() + 4;
}

bool PuntoRepostaje::salioDePantalla() const{
    return tanques->x() + tanques->pixmap().width() < 0;
}
