#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H
#include <QGraphicsView>
#include <QKeyEvent>
#include "Juego.h"

// Muestra la escena del juego y le pasa las teclas presionadas
class VistaJuego : public QGraphicsView{
    public:
        VistaJuego(Juego *juegoAMostrar, QWidget *widgetPadre = nullptr);

    protected:
        void keyPressEvent(QKeyEvent *eventoTeclado) override;
        void keyReleaseEvent(QKeyEvent *eventoTeclado) override;
        void focusOutEvent(QFocusEvent *eventoFoco) override;

    private:
        Juego *juego;
};

#endif
