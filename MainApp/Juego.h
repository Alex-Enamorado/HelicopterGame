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

// Escena de la partida: tiene el bucle principal y los objetos del juego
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
        Escudo *escudo;                         // hijo del helicoptero; se borra con el
        PuntoRescate *puntoRescate = nullptr;   // solo hay uno a la vez, o ninguno
        QTimer temporizadorJuego;
        QElapsedTimer relojEntreCuadros;
        qint64 nanosegundosAnteriores = 0;

        // Hilo secundario del viento, la artilleria y los misiles; el calculador vive en ese hilo
        QThread hiloAmbiente;
        CalculadorAmbiente *calculadorAmbiente;
        double vientoActualX = 0;
        double vientoActualY = 0;
        double guiaMisilesX = 0;      // punto hacia donde vuelan los misiles (lo calcula el hilo)
        double guiaMisilesY = 0;

        EstadoJuego estado = JUGANDO;
        int puntaje = 0;              // se acumula de un nivel al siguiente
        int puntajeInicioNivel = 0;   // al reintentar un nivel se vuelve a este valor
        QString nombreJugador = "PILOTO";
        GestorArchivos archivos;
        Sonidos sonidos;
        int vidas = vidasMaximas;
        int rescatados = 0;
        int metaRescatados = 5;
        double tiempoLimite = 120;
        double tiempoRestante = 120;
        bool modoArcade = false;      // modo infinito: sin meta ni tiempo limite
        int etapa = 1;                // etapa del arcade; sube cada segundosPorEtapa
        double tiempoJugado = 0;      // en el arcade el tiempo cuenta hacia arriba
        double distanciaParaSiguiente = 300;
        int obstaculosDesdeRescate = 0;
        double tiempoAbordaje = 0;
        double tiempoDesdeDisparo = 1;
        double tiempoBannerNivel = 0;
        double tiempoHumo = 0;
        double tiempoHumoGranadas = 0;
        double tiempoCorriente = 0;
        bool aterrizadoEnHelipad = false;

        double combustible = 100;     // porcentaje; solo se usa en los niveles 2 y 3
        double distanciaParaRecolectable = 500;
        int municion = municionInicial;
        int monedasGuardadas = 0;   // las que ya estaban en skins.txt al empezar
        int monedasNivel = 0;       // las recogidas desde la ultima vez que se guardaron
        bool tieneArma = false;     // mejoras compradas en el SHOP (skins.txt)
        bool tieneEscudo = false;
        bool tocaCombustible = false;   // para alternar bidones y cajas de balas

        double tiempoParaOleada = 20;
        int misilesPorLanzar = 0;
        double tiempoEntreMisiles = 0;

        bool teclaEspacioPresionada = false;
        bool teclaFlechaArribaPresionada = false;
};

#endif
