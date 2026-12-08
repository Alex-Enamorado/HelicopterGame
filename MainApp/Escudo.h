#ifndef ESCUDO_H
#define ESCUDO_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

// Burbuja que protege al helicoptero. Es un sprite hijo del helicoptero: se mueve y gira con el.
// Encendida dura duracionEscudo segundos y se puede volver a usar cada recargaEscudo segundos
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
        Animacion animacionNormal;        // la burbuja brillando
        Animacion animacionAcabandose;    // la burbuja parpadeando, cuando ya se va a apagar
        double tiempoActivo = 0;    // segundos que le quedan encendido (0 = apagado)
        double tiempoRecarga = 0;   // segundos para poder usarlo otra vez (0 = listo)
};

#endif
