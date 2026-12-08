#include "VentanaPrincipal.h"

using namespace std;

VentanaPrincipal::VentanaPrincipal(QWidget *widgetPadre)
    : QStackedWidget(widgetPadre){
    // Todos tienen como padre a la ventana, Qt los borra al cerrarla
    menuPrincipal = new MenuPrincipal(this);
    pantallaInstrucciones = new PantallaInstrucciones(this);
    pantallaNiveles = new PantallaNiveles(this);
    pantallaRecords = new PantallaRecords(this);
    pantallaTienda = new PantallaTienda(this);
    juego = new Juego(this);
    vistaJuego = new VistaJuego(juego, this);

    addWidget(menuPrincipal);
    addWidget(pantallaInstrucciones);
    addWidget(pantallaNiveles);
    addWidget(pantallaRecords);
    addWidget(pantallaTienda);
    addWidget(vistaJuego);
    setCurrentWidget(menuPrincipal);

    setFixedSize(1024, 600);
    setWindowTitle("Helicopter Rescue");

    // El menu aparece con el ultimo nombre que se uso (jugador.txt)
    menuPrincipal->setNombreJugador(archivos.leerUltimoJugador());
    revisarPartidaGuardada();

    connect(menuPrincipal, &MenuPrincipal::jugar, this, &VentanaPrincipal::iniciarJuego);
    connect(menuPrincipal, &MenuPrincipal::arcade, this, &VentanaPrincipal::iniciarArcade);
    connect(menuPrincipal, &MenuPrincipal::continuar, this, &VentanaPrincipal::continuarPartida);
    connect(menuPrincipal, &MenuPrincipal::niveles, this, &VentanaPrincipal::mostrarNiveles);
    connect(menuPrincipal, &MenuPrincipal::records, this, &VentanaPrincipal::mostrarRecords);
    connect(menuPrincipal, &MenuPrincipal::tienda, this, &VentanaPrincipal::mostrarTienda);
    connect(menuPrincipal, &MenuPrincipal::instrucciones, this, &VentanaPrincipal::mostrarInstrucciones);
    connect(menuPrincipal, &MenuPrincipal::salir, this, &VentanaPrincipal::close);
    connect(pantallaInstrucciones, &PantallaInstrucciones::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(pantallaNiveles, &PantallaNiveles::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(pantallaNiveles, &PantallaNiveles::nivelElegido, this, &VentanaPrincipal::jugarNivel);
    connect(pantallaRecords, &PantallaRecords::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(pantallaTienda, &PantallaTienda::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(juego, &Juego::salirAlMenu, this, &VentanaPrincipal::mostrarMenu);
}

void VentanaPrincipal::mostrarMenu(){
    juego->detener();
    revisarPartidaGuardada();
    setCurrentWidget(menuPrincipal);
}

// CONTINUE se habilita solo si partida.txt tiene una partida valida
void VentanaPrincipal::revisarPartidaGuardada(){
    QString nombre;
    int nivel = 1;
    int puntaje = 0;
    menuPrincipal->setPuedeContinuar(archivos.cargarPartida(nombre, nivel, puntaje));
}

void VentanaPrincipal::mostrarNiveles(){
    pantallaNiveles->actualizar();
    setCurrentWidget(pantallaNiveles);
}

void VentanaPrincipal::mostrarRecords(){
    pantallaRecords->actualizar();
    setCurrentWidget(pantallaRecords);
}

// Se vuelve a leer skins.txt porque en la partida se ganan monedas
void VentanaPrincipal::mostrarTienda(){
    pantallaTienda->actualizar();
    setCurrentWidget(pantallaTienda);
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

// PLAY: partida nueva desde el nivel 1
void VentanaPrincipal::iniciarJuego(){
    empezarPartida(1, 0);
}

// ARCADE: modo infinito, siempre desde la etapa 1
void VentanaPrincipal::iniciarArcade(){
    prepararJugador();
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciarArcade();
}

// CONTINUE: sigue la partida guardada, con el nivel, el puntaje y el piloto que tenia
void VentanaPrincipal::continuarPartida(){
    QString nombre;
    int nivel = 1;
    int puntaje = 0;
    if(!archivos.cargarPartida(nombre, nivel, puntaje)){
        revisarPartidaGuardada();
        return;
    }
    menuPrincipal->setNombreJugador(nombre);
    empezarPartida(nivel, puntaje);
}

// Desde la seleccion de niveles se juega ese nivel con el puntaje en 0
void VentanaPrincipal::jugarNivel(int numeroNivel){
    empezarPartida(numeroNivel, 0);
}

void VentanaPrincipal::empezarPartida(int numeroNivel, int puntajeInicial){
    prepararJugador();
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciar(numeroNivel, puntajeInicial);
}
