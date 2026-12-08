#ifndef HUD_H
#define HUD_H
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QGraphicsRectItem>
#include <QString>
#include "Constantes.h"
#include "Animacion.h"

// Informacion de la partida en la franja de arriba y mensajes de fin de mision
class Hud{
    public:
        Hud(QGraphicsScene *escena);

        void setModoArcade(bool esArcade);
        void actualizar(int vidas, int rescatados, int metaRescatados, double segundos, int numeroNivel, int puntaje);
        void mostrarMensaje(const QString &rutaBanner, const QString &texto);
        void ocultarMensaje();
        void mostrarNivel(const QString &rutaBanner, const QString &nombreNivel);
        void ocultarNivel();
        void mostrarViento(double vientoX, double vientoY, double segundosTranscurridos);
        void mostrarCombustible(bool visible, double porcentaje);
        void mostrarMunicion(int balas);
        void mostrarMonedas(int monedas);
        void mostrarEscudo(bool visible, double tiempoActivo, double tiempoRecarga);
        void mostrarAlerta(const QString &texto, double segundos);
        void actualizarAlerta(double segundosTranscurridos);
        void ocultarAlerta();

        static QString formatearTiempo(double segundos);
        static int fuerzaViento(double vientoX, double vientoY);

    private:
        void crearFranjaSuperior(QGraphicsScene *escena);
        void crearPanelViento(QGraphicsScene *escena);
        void crearIndicadorCombustible(QGraphicsScene *escena);
        void crearPanelBalasYMonedas(QGraphicsScene *escena);
        void crearPanelEscudo(QGraphicsScene *escena);
        void crearAvisosYMensajes(QGraphicsScene *escena);
        void centrarTexto(QGraphicsTextItem *texto);
        QGraphicsTextItem *crearTexto(QGraphicsScene *escena, double x, double y);

        // La escena es la duena de todos estos items y los borra al final
        QGraphicsPixmapItem *corazones[vidasMaximas];
        QGraphicsTextItem *textoRescatados;
        QGraphicsTextItem *textoNivel;
        QGraphicsTextItem *textoTiempo;
        QGraphicsTextItem *textoPuntaje;
        QGraphicsPixmapItem *barrasViento;
        QPixmap imagenesFuerzaViento[4];   // barras de fuerza 0, 1, 2 y 3
        QGraphicsPixmapItem *anemometro;
        Animacion animacionAnemometro;
        QGraphicsPixmapItem *rosaVientos;
        QPixmap rosaSinAguja;
        Animacion animacionRosa;
        QString direccionViento;            // direccion de la aguja cargada (vacio = calma)
        QGraphicsPixmapItem *indicadorCombustible;
        QGraphicsRectItem *barraCombustible;
        QGraphicsTextItem *textoMunicion;
        QGraphicsTextItem *textoMonedas;
        QGraphicsRectItem *panelEscudo;
        QGraphicsTextItem *textoEscudo;
        QGraphicsTextItem *textoAlerta;
        double tiempoAlerta = 0;
        QPixmap corazonLleno;
        QPixmap corazonVacio;

        QGraphicsRectItem *panelMensaje;
        QGraphicsPixmapItem *bannerMensaje;
        QGraphicsTextItem *textoMensaje;

        QGraphicsPixmapItem *bannerNivel;
        QGraphicsTextItem *textoNombreNivel;

        bool modoArcade = false;
};

#endif
