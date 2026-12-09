#ifndef EFECTO_H
#define EFECTO_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

enum TipoEfecto { EXPLOSION_GRANDE, EXPLOSION_PEQUENA, POLVO, HUMO, BRILLO, CORRIENTE_DERECHA, CORRIENTE_IZQUIERDA };

// efecto
class Efecto : public QGraphicsPixmapItem{
    public:
        Efecto(TipoEfecto tipoDeEfecto, double centroX, double centroY);

        void actualizar(double segundosTranscurridos, double avance);
        bool termino() const;

    private:
        Animacion animacion;
        double velocidadX = 0;
        double velocidadY = 0;
};

#endif
