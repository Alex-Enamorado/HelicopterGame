#ifndef ESCUDO_H
#define ESCUDO_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

// escudo
class Escudo : public QGraphicsPixmapItem{
    public:
        Escudo(QGraphicsPixmapItem *helicoptero);

        void activar();
        void actualizar(double segundosTranscurridos);
        void apagar();
        bool estaActivo() const;
        bool estaListo() const;
        double getTiempoActivo() const;
        double getTiempoRecarga() const;

    private:
        Animacion animacionNormal;        // normal
        Animacion animacionAcabandose;    // parpadeando
        double tiempoActivo = 0;    // tiempo activo
        double tiempoRecarga = 0;   // recarga
};

#endif
