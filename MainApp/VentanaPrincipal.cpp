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

    // El menu aparece con el ultimo nombre que se uso (jugador.txt)
    menuPrincipal->setNombreJugador(archivos.leerUltimoJugador());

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

// Toma el nombre del menu, lo limpia, lo guarda y se lo pasa al juego
void VentanaPrincipal::prepararJugador(){
    QString nombre = GestorArchivos::limpiarNombre(menuPrincipal->getNombreJugador());
    menuPrincipal->setNombreJugador(nombre);
    archivos.guardarUltimoJugador(nombre);
    juego->setJugador(nombre);
}

void VentanaPrincipal::iniciarJuego(){
    prepararJugador();
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciar(1);
}
