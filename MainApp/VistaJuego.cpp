#include "VistaJuego.h"

using namespace std;

VistaJuego::VistaJuego(Juego *juegoAMostrar, QWidget *widgetPadre)
    : QGraphicsView(juegoAMostrar, widgetPadre){
    juego = juegoAMostrar;
    setFocusPolicy(Qt::StrongFocus);
    setFixedSize(1024, 600);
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
