#ifndef VISTAJUEGO_H
#define VISTAJUEGO_H
#include <QGraphicsView>
#include <QKeyEvent>
#include "Juego.h"

// vista juego
class VistaJuego : public QGraphicsView{
    public:
        VistaJuego(Juego *juegoAMostrar, QWidget *widgetPadre = nullptr);

    protected:
        void keyPressEvent(QKeyEvent *eventoTeclado) override;
        void keyReleaseEvent(QKeyEvent *eventoTeclado) override;
        void focusOutEvent(QFocusEvent *eventoFoco) override;
        void resizeEvent(QResizeEvent *eventoTamano) override;
        void drawForeground(QPainter *pintor, const QRectF &zonaVisible) override;

    private:
        Juego *juego;
};

#endif
