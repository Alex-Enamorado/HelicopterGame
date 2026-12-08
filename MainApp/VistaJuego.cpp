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
    // El fondo se mueve en cada cuadro, asi que se redibuja toda la vista de una vez
    setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

// Al mantener una tecla, Windows repite el evento; esas repeticiones se ignoran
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

// Si la ventana pierde el foco, se sueltan las teclas y se pausa la partida
void VistaJuego::focusOutEvent(QFocusEvent *eventoFoco){
    juego->soltarTeclas();
    juego->pausar();
    QGraphicsView::focusOutEvent(eventoFoco);
}
