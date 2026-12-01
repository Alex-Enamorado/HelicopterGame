#include "VistaJuego.h"

using namespace std;

VistaJuego::VistaJuego(Juego *juego, QWidget *widgetPadre)
    : QGraphicsView(juego, widgetPadre), juego(juego){
    setFocusPolicy(Qt::StrongFocus);
    setFixedSize(1024, 600);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    setFrameShape(QFrame::NoFrame);
    // El fondo se mueve en cada cuadro, asi que se redibuja toda la vista de una vez
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

void VistaJuego::keyPressEvent(QKeyEvent *eventoTeclado){
    if(eventoTeclado->isAutoRepeat()){ return; }
    juego->procesarTecla(eventoTeclado->key(), true);
}

void VistaJuego::keyReleaseEvent(QKeyEvent *eventoTeclado){
    if(eventoTeclado->isAutoRepeat()){ return; }
    juego->procesarTecla(eventoTeclado->key(), false);
}

void VistaJuego::focusOutEvent(QFocusEvent *eventoFoco){
    juego->soltarTeclas();
    juego->pausar();
    QGraphicsView::focusOutEvent(eventoFoco);
}
