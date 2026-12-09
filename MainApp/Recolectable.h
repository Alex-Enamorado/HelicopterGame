#ifndef RECOLECTABLE_H
#define RECOLECTABLE_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

enum TipoRecolectable { COMBUSTIBLE, MUNICION, MONEDA };

// recolectable
class Recolectable : public QGraphicsPixmapItem{
    public:
        Recolectable(TipoRecolectable tipoDeRecolectable, double centroX, double centroY);

        void actualizar(double segundosTranscurridos, double avance);
        bool salioDePantalla() const;
        TipoRecolectable getTipo() const;

    private:
        TipoRecolectable tipo;
        Animacion animacion;
        double alturaBase;        // altura base
        double tiempoVida = 0;
};

#endif
