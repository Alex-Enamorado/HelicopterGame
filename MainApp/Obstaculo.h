#ifndef OBSTACULO_H
#define OBSTACULO_H
#include <QGraphicsPixmapItem>
#include <QString>
#include "Animacion.h"

enum TipoObstaculo { TORRE, CASA, DRON, HELI_ENEMIGO, RAFAGA };

// obstaculo
class Obstaculo : public QGraphicsPixmapItem{
    public:
        Obstaculo(TipoObstaculo tipoDeObstaculo, double posicionX, int tema);

        void actualizar(double segundosTranscurridos, double avance);
        bool salioDePantalla() const;
        void apuntar(double centroX, double centroY);
        void colocarCentro(double centroX, double centroY);
        void explotar();
        bool termino() const;
        bool esGranada() const;
        bool esPeligroso() const;
        bool detieneBalas() const;
        bool esDestructible() const;
        bool puedeDisparar() const;
        bool listoParaDisparar(double segundosTranscurridos, double intervalo);
        void derribar(bool porJugador);
        bool estaDerribado() const;
        bool fueDerribadoPorJugador() const;
        QString descripcionDerribo() const;
        QString descripcionChoque() const;
        int getPuntos() const;
        int getMonedas() const;

    private:
        void actualizarRafaga(double segundosTranscurridos);

        TipoObstaculo tipo;
        Animacion animacion;
        QGraphicsPixmapItem *contorno = nullptr;   // contorno
        double velocidadX = 0;
        double velocidadY = 0;
        double rapidezVertical = 0;       // rebote
        double limiteArriba = 0;
        double limiteAbajo = 0;
        double tiempoParaDisparar = 1.0;
        // para la granada
        QPixmap imagenGranada;            // imagen granada
        double objetivoY = 0;             // altura explosion
        bool exploto = false;
        double tiempoExplosion = 0;       // tiempo explosion
        bool derribado = false;           // derribado
        bool derribadoPorJugador = false;
};

#endif
