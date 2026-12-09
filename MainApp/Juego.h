#ifndef JUEGO_H
#define JUEGO_H
#include <QGraphicsScene>
#include <QTimer>
#include <QElapsedTimer>
#include <QThread>
#include <QString>
#include "Helicoptero.h"
#include "Fondo.h"
#include "GestorObstaculos.h"
#include "GestorEfectos.h"
#include "Hud.h"
#include "PuntoRescate.h"
#include "GestorRecolectables.h"
#include "ListaProyectiles.h"
#include "PilaEventos.h"
#include "Nivel.h"
#include "CalculadorAmbiente.h"
#include "GestorArchivos.h"
#include "Escudo.h"
#include "Sonidos.h"

enum EstadoJuego { JUGANDO, GANADO, PERDIDO, PAUSADO };

// escena juego
class Juego : public QGraphicsScene{
    Q_OBJECT

    public:
        Juego(QObject *objetoPadre = nullptr);
        ~Juego();

        void iniciar(int numeroNivel, int puntajeInicial);
        void iniciarArcade();
        void detener();
        void procesarTecla(int codigoTecla, bool estaPresionada);
        void soltarTeclas();
        void pausar();
        void setJugador(const QString &nombre);

    signals:
        void salirAlMenu();
        void configurarAmbiente(double vientoX, double vientoY, double turbulencia, bool artilleria);
        void radarActualizado(double posicionX, double posicionY, double velocidadX, double velocidadY);

    private slots:
        void actualizarCuadro();
        void recibirViento(double vientoX, double vientoY);
        void recibirDisparoArtilleria(double objetivoX, double objetivoY);
        void recibirGuiaMisiles(double objetivoX, double objetivoY);

    private:
        void empezar();
        void reiniciarPartida();
        double calcularTiempoDelCuadro();
        void moverMundo(double segundosTranscurridos);
        void revisarReglas(double segundosTranscurridos);
        void actualizarTiempoLimite(double segundosTranscurridos);
        void actualizarEtapa(double segundosTranscurridos);
        void mostrarDatosEnHud();
        void actualizarHud(double segundosTranscurridos);
        void revisarLimites();
        void revisarTecho();
        void revisarSuelo();
        double moverCamara();
        void generarElementos(double avance);
        void revisarColisiones();
        void procesarDerribos();
        void procesarObstaculosDerribados();
        void procesarMisilesDerribados();
        void dispararEnemigos(double segundosTranscurridos);
        void crearBalaEnemiga(Obstaculo *tirador);
        void actualizarMisiles(double segundosTranscurridos, double avance);
        void lanzarMisil();
        void soltarHumo(double segundosTranscurridos);
        void soltarHumoGranadas(double segundosTranscurridos);
        void soltarCorrientes(double segundosTranscurridos);
        double centroHelicopteroX() const;
        double centroHelicopteroY() const;
        void actualizarRescate(double segundosTranscurridos);
        void borrarPuntoRescate();
        void generarRecolectables(double avance);
        void revisarRecolectables();
        void recogerCombustible();
        void recogerMunicion();
        void recogerMoneda();
        void soltarMonedas(double centroX, double centroY, int cantidad);
        void guardarMonedas();
        void guardarOpcionesAudio();
        void actualizarCombustible(double segundosTranscurridos);
        void disparar();
        void activarEscudo();
        void registrarEvento(const QString &descripcion);
        QString textoBitacora();
        void recibirImpacto(const QString &causa);
        void recibirDanio(const QString &causa);
        void perder(const QString &causa);
        void ganar();
        int calcularBono();
        QString guardarResultadoArcade();
        QString guardarProgreso();
        void continuar();
        void alternarPausa();
        void procesarTeclaDeVuelo(int codigoTecla, bool estaPresionada);

        Nivel nivel;
        Fondo fondo;
        GestorObstaculos gestorObstaculos;
        GestorEfectos efectos;
        GestorRecolectables recolectables;
        ListaProyectiles proyectiles;
        ListaProyectiles balasEnemigas;
        ColaMisiles misiles;
        PilaEventos bitacora;
        Hud hud;
        Helicoptero *helicoptero;
        Escudo *escudo;                         // hijo del heli
        PuntoRescate *puntoRescate = nullptr;   // solo uno
        QTimer temporizadorJuego;
        QElapsedTimer relojEntreCuadros;
        qint64 nanosegundosAnteriores = 0;

        // hilo ambiente
        QThread hiloAmbiente;
        CalculadorAmbiente *calculadorAmbiente;
        double vientoActualX = 0;
        double vientoActualY = 0;
        double guiaMisilesX = 0;      // guia misiles
        double guiaMisilesY = 0;

        EstadoJuego estado = JUGANDO;
        int puntaje = 0;              // puntaje total
        int puntajeInicioNivel = 0;   // para reintentar
        QString nombreJugador = "PILOTO";
        GestorArchivos archivos;
        Sonidos sonidos;
        int vidas = vidasMaximas;
        int rescatados = 0;
        int metaRescatados = 5;
        double tiempoLimite = 120;
        double tiempoRestante = 120;
        bool modoArcade = false;      // modo infinito
        int etapa = 1;                // etapa
        double tiempoJugado = 0;      // tiempo jugado
        double distanciaParaSiguiente = 300;
        int obstaculosDesdeRescate = 0;
        double tiempoAbordaje = 0;
        double tiempoDesdeDisparo = 1;
        double tiempoBannerNivel = 0;
        double tiempoHumo = 0;
        double tiempoHumoGranadas = 0;
        double tiempoCorriente = 0;
        bool aterrizadoEnHelipad = false;

        double combustible = 100;     // porcentaje
        double distanciaParaRecolectable = 500;
        int municion = municionInicial;
        int monedasGuardadas = 0;   // monedas guardadas
        int monedasNivel = 0;       // monedas nuevas
        bool tieneArma = false;     // mejoras
        bool tieneEscudo = false;
        bool tocaCombustible = false;   // alternar

        double tiempoParaOleada = 20;
        int misilesPorLanzar = 0;
        double tiempoEntreMisiles = 0;

        bool teclaEspacioPresionada = false;
        bool teclaFlechaArribaPresionada = false;
};

#endif
