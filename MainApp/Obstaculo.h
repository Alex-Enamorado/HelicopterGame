#ifndef OBSTACULO_H
#define OBSTACULO_H
#include <QGraphicsPixmapItem>
#include <QString>
#include "Animacion.h"

enum TipoObstaculo { TORRE, CASA, DRON, HELI_ENEMIGO, RAFAGA };

// Obstaculo del escenario: estatico (torre, casa) o dinamico (dron, helicoptero enemigo).
// TORRE es el obstaculo alto y CASA el bajo; su imagen depende del escenario.
// RAFAGA es el disparo de la artilleria: una granada sube desde el suelo y al llegar a su altura
// explota. Hace dano la granada (si choca con el helicoptero explota ahi) y la explosion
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
        QGraphicsPixmapItem *contorno = nullptr;   // borde rojo (hijo del obstaculo); la rafaga lo esconde al explotar
        double velocidadX = 0;
        double velocidadY = 0;
        double rapidezVertical = 0;       // los que vuelan rebotan entre dos alturas
        double limiteArriba = 0;
        double limiteAbajo = 0;
        double tiempoParaDisparar = 1.0;
        // Solo los usa la rafaga de artilleria
        QPixmap imagenGranada;            // lo que se ve mientras sube
        double objetivoY = 0;             // altura donde explota
        bool exploto = false;
        double tiempoExplosion = 0;       // segundos desde que exploto
        bool derribado = false;           // se marca aqui y Juego lo borra despues
        bool derribadoPorJugador = false;
};

#endif
