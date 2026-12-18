#include "VistaJuego.h"
#include "Constantes.h"
#include <QPainterPath>

using namespace std;

VistaJuego::VistaJuego(Juego *juegoAMostrar, QWidget *widgetPadre)
    : QGraphicsView(juegoAMostrar, widgetPadre){
    juego = juegoAMostrar;
    setFocusPolicy(Qt::StrongFocus);
    setAlignment(Qt::AlignCenter);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    // redibujar todo
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

// ignorar repetidas
void VistaJuego::keyPressEvent(QKeyEvent *eventoTeclado){
    if(eventoTeclado->isAutoRepeat()){
        return;
    }
    juego->procesarTecla(eventoTeclado->key(), true);
}

void VistaJuego::keyReleaseEvent(QKeyEvent *eventoTeclado){
    if(eventoTeclado->isAutoRepeat()){
        return;
    }
    juego->procesarTecla(eventoTeclado->key(), false);
}

// pausa sola
void VistaJuego::focusOutEvent(QFocusEvent *eventoFoco){
    juego->soltarTeclas();
    juego->pausar();
    QGraphicsView::focusOutEvent(eventoFoco);
}

// escalar escena
void VistaJuego::resizeEvent(QResizeEvent *eventoTamano){
    QGraphicsView::resizeEvent(eventoTamano);
    // misma escala en x y en y
    double escalaAncho = viewport()->width() / (double)anchoEscena;
    double escalaAlto = viewport()->height() / (double)altoEscena;
    double escala = escalaAncho;
    if(escalaAlto < escala){
        escala = escalaAlto;
    }
    resetTransform();
    scale(escala, escala);
}

// tapar bordes
void VistaJuego::drawForeground(QPainter *pintor, const QRectF &zonaVisible){
    QGraphicsView::drawForeground(pintor, zonaVisible);
    // negro fuera de la escena
    QPainterPath afuera;
    afuera.addRect(zonaVisible);
    QPainterPath escena;
    escena.addRect(sceneRect());
    pintor->fillPath(afuera.subtracted(escena), Qt::black);
}
