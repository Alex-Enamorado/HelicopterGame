#ifndef PUNTOREPOSTAJE_H
#define PUNTOREPOSTAJE_H
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>

// Punto de repostaje: una plataforma para aterrizar con tanques de combustible al lado
class PuntoRepostaje{
    public:
        PuntoRepostaje(QGraphicsScene *escena, double posicionX);
        ~PuntoRepostaje();

        void actualizar(double avance);
        bool estaSobrePlataforma(QGraphicsPixmapItem *helicoptero) const;
        double getAlturaPlataforma() const;
        bool salioDePantalla() const;

    private:
        QGraphicsPixmapItem *plataforma;
        QGraphicsPixmapItem *tanques;
};

#endif
