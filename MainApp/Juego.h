#ifndef JUEGO_H
#define JUEGO_H
#include <QGraphicsScene>
#include <QTimer>
#include <QElapsedTimer>
#include "Helicoptero.h"
#include "Fondo.h"
#include "GestorObstaculos.h"

// Escena de la partida: tiene el bucle principal y los objetos del juego
class Juego : public QGraphicsScene{
    Q_OBJECT

    public:
        explicit Juego(QObject *objetoPadre = nullptr);

        void iniciar();
        void detener();
        void procesarTecla(int codigoTecla, bool estaPresionada);
        void soltarTeclas();

    private slots:
        void actualizarCuadro();

    private:
        void revisarLimites();
        double moverCamara();
        void generarElementos(double avance);

        Fondo fondo;
        GestorObstaculos gestorObstaculos;
        Helicoptero *helicoptero;
        double distanciaParaSiguiente = 300;
        QTimer temporizadorJuego;
        QElapsedTimer relojEntreCuadros;

        bool teclaEspacioPresionada = false;
        bool teclaFlechaArribaPresionada = false;
};

#endif
