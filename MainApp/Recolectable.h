#ifndef RECOLECTABLE_H
#define RECOLECTABLE_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

enum TipoRecolectable { COMBUSTIBLE, MUNICION, MONEDA };

// Objeto que flota en el aire (bidon de combustible, caja de balas o moneda)
// y que el helicoptero recoge al tocarlo
class Recolectable : public QGraphicsPixmapItem{
    public:
        Recolectable(TipoRecolectable tipoDeRecolectable, double centroX, double centroY);

        void actualizar(double segundosTranscurridos, double avance);
        bool salioDePantalla() const;
        TipoRecolectable getTipo() const;

    private:
        TipoRecolectable tipo;
        Animacion animacion;
        double alturaBase;        // altura alrededor de la cual flota
        double tiempoVida = 0;
};

#endif
