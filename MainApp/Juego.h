#ifndef JUEGO_H
#define JUEGO_H
#include <QGraphicsScene>
#include <QTimer>
#include <QElapsedTimer>
#include <QString>
#include "Helicoptero.h"
#include "Fondo.h"
#include "GestorObstaculos.h"
#include "Hud.h"

enum EstadoJuego { JUGANDO, GANADO, PERDIDO };

// Escena de la partida: tiene el bucle principal y los objetos del juego
class Juego : public QGraphicsScene{
    Q_OBJECT

    public:
        explicit Juego(QObject *objetoPadre = nullptr);

        void iniciar();
        void detener();
        void procesarTecla(int codigoTecla, bool estaPresionada);
        void soltarTeclas();

    signals:
        void salirAlMenu();

    private slots:
        void actualizarCuadro();

    private:
        void reiniciarPartida();
        void revisarLimites();
        double moverCamara();
        void generarElementos(double avance);
        void revisarColisiones();
        void recibirDanio(const QString &causa);
        void perder(const QString &causa);

        Fondo fondo;
        GestorObstaculos gestorObstaculos;
        Hud hud;
        Helicoptero *helicoptero;
        QTimer temporizadorJuego;
        QElapsedTimer relojEntreCuadros;
        qint64 nanosegundosAnteriores = 0;

        EstadoJuego estado = JUGANDO;
        int vidas = vidasMaximas;
        int rescatados = 0;
        int metaRescatados = 5;
        double tiempoRestante = 120;
        double distanciaParaSiguiente = 300;

        bool teclaEspacioPresionada = false;
        bool teclaFlechaArribaPresionada = false;
};

#endif
