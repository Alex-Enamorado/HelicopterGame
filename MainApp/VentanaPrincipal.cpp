#include "VentanaPrincipal.h"

using namespace std;

VentanaPrincipal::VentanaPrincipal(QWidget *widgetPadre)
    : QStackedWidget(widgetPadre){
    // Todos tienen como padre a la ventana, Qt los borra al cerrarla
    menuPrincipal = new MenuPrincipal(this);
    pantallaInstrucciones = new PantallaInstrucciones(this);
    juego = new Juego(this);
    vistaJuego = new VistaJuego(juego, this);

    addWidget(menuPrincipal);
    addWidget(pantallaInstrucciones);
    addWidget(vistaJuego);
    setCurrentWidget(menuPrincipal);

    setFixedSize(1024, 600);
    setWindowTitle("Helicopter Rescue");

    connect(menuPrincipal, &MenuPrincipal::jugar, this, &VentanaPrincipal::iniciarJuego);
    connect(menuPrincipal, &MenuPrincipal::instrucciones, this, &VentanaPrincipal::mostrarInstrucciones);
    connect(menuPrincipal, &MenuPrincipal::salir, this, &VentanaPrincipal::close);
    connect(pantallaInstrucciones, &PantallaInstrucciones::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(juego, &Juego::salirAlMenu, this, &VentanaPrincipal::mostrarMenu);
}

void VentanaPrincipal::mostrarMenu(){
    juego->detener();
    setCurrentWidget(menuPrincipal);
}

void VentanaPrincipal::mostrarInstrucciones(){
    setCurrentWidget(pantallaInstrucciones);
}

void VentanaPrincipal::iniciarJuego(){
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciar(1);
}
