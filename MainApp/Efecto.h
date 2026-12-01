#ifndef EFECTO_H
#define EFECTO_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

enum TipoEfecto { EXPLOSION_GRANDE, EXPLOSION_PEQUENA, POLVO, HUMO, BRILLO };

// Animacion que se ve una sola vez (explosion, polvo, humo o brillo) y despues se borra
class Efecto : public QGraphicsPixmapItem{
    public:
        Efecto(TipoEfecto tipoDeEfecto, double centroX, double centroY);

        void actualizar(double segundosTranscurridos, double avance);
        bool termino() const;

    private:
        Animacion animacion;
        double velocidadY = 0;
};

#endif
