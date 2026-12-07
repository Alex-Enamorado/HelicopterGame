#ifndef HUD_H
#define HUD_H
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QGraphicsRectItem>
#include <QString>
#include "Constantes.h"

// Informacion de la partida en la franja de arriba y mensajes de fin de mision
class Hud{
    public:
        Hud(QGraphicsScene *escena);

        void actualizar(int vidas, int rescatados, int metaRescatados, double segundosRestantes, int numeroNivel, int puntaje);
        void mostrarMensaje(const QString &rutaBanner, const QString &texto);
        void ocultarMensaje();
        void mostrarNivel(const QString &rutaBanner, const QString &nombreNivel);
        void ocultarNivel();
        void mostrarViento(double vientoX, double vientoY);
        void mostrarCombustible(bool visible, double porcentaje);
        void mostrarMunicion(int balas);
        void mostrarMonedas(int monedas);
        void mostrarAlerta(const QString &texto, double segundos);
        void actualizarAlerta(double segundosTranscurridos);
        void ocultarAlerta();

        static QString formatearTiempo(double segundos);

    private:
        QGraphicsTextItem *crearTexto(QGraphicsScene *escena, double x, double y);

        // La escena es la duena de todos estos items y los borra al final
        QGraphicsPixmapItem *corazones[vidasMaximas];
        QGraphicsTextItem *textoRescatados;
        QGraphicsTextItem *textoNivel;
        QGraphicsTextItem *textoTiempo;
        QGraphicsTextItem *textoPuntaje;
        QGraphicsTextItem *textoViento;
        QGraphicsPixmapItem *indicadorCombustible;
        QGraphicsRectItem *barraCombustible;
        QGraphicsTextItem *textoMunicion;
        QGraphicsTextItem *textoMonedas;
        QGraphicsTextItem *textoAlerta;
        double tiempoAlerta = 0;
        QPixmap corazonLleno;
        QPixmap corazonVacio;

        QGraphicsRectItem *panelMensaje;
        QGraphicsPixmapItem *bannerMensaje;
        QGraphicsTextItem *textoMensaje;

        QGraphicsPixmapItem *bannerNivel;
        QGraphicsTextItem *textoNombreNivel;
};

#endif
