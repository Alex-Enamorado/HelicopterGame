#include "VentanaPrincipal.h"

using namespace std;

VentanaPrincipal::VentanaPrincipal(QWidget *widgetPadre)
    : QStackedWidget(widgetPadre){
    // Todos tienen como padre a la ventana, Qt los borra al cerrarla
    menuPrincipal = new MenuPrincipal(this);
    juego = new Juego(this);
    vistaJuego = new VistaJuego(juego, this);

    addWidget(menuPrincipal);
    addWidget(vistaJuego);
    setCurrentWidget(menuPrincipal);

    setFixedSize(1024, 600);
    setWindowTitle("Helicopter Rescue");

    connect(menuPrincipal, &MenuPrincipal::jugar, this, &VentanaPrincipal::iniciarJuego);
}

void VentanaPrincipal::iniciarJuego(){
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciar();
}
