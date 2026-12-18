#include "VentanaPrincipal.h"

using namespace std;

VentanaPrincipal::VentanaPrincipal(QWidget *widgetPadre)
    : QStackedWidget(widgetPadre){
    // crear pantallas
    pantallaLogin = new PantallaLogin(this);
    menuPrincipal = new MenuPrincipal(this);
    pantallaInstrucciones = new PantallaInstrucciones(this);
    pantallaNiveles = new PantallaNiveles(this);
    pantallaRecords = new PantallaRecords(this);
    pantallaTienda = new PantallaTienda(this);
    pantallaAudio = new PantallaAudio(this);
    pantallaHistoria = new PantallaHistoria(this);
    juego = new Juego(this);
    vistaJuego = new VistaJuego(juego, this);

    addWidget(pantallaLogin);
    addWidget(menuPrincipal);
    addWidget(pantallaInstrucciones);
    addWidget(pantallaNiveles);
    addWidget(pantallaRecords);
    addWidget(pantallaTienda);
    addWidget(pantallaAudio);
    addWidget(pantallaHistoria);
    addWidget(vistaJuego);
    // login primero
    setCurrentWidget(pantallaLogin);

    // se puede agrandar
    resize(1024, 600);
    setMinimumSize(1024, 600);
    setWindowTitle("Helicopter Rescue");

    connect(pantallaLogin, &PantallaLogin::sesionIniciada, this, &VentanaPrincipal::iniciarSesion);
    connect(pantallaLogin, &PantallaLogin::salir, this, &VentanaPrincipal::close);
    connect(menuPrincipal, &MenuPrincipal::jugar, this, &VentanaPrincipal::iniciarJuego);
    connect(menuPrincipal, &MenuPrincipal::arcade, this, &VentanaPrincipal::iniciarArcade);
    connect(menuPrincipal, &MenuPrincipal::continuar, this, &VentanaPrincipal::continuarPartida);
    connect(menuPrincipal, &MenuPrincipal::niveles, this, &VentanaPrincipal::mostrarNiveles);
    connect(menuPrincipal, &MenuPrincipal::records, this, &VentanaPrincipal::mostrarRecords);
    connect(menuPrincipal, &MenuPrincipal::tienda, this, &VentanaPrincipal::mostrarTienda);
    connect(menuPrincipal, &MenuPrincipal::audio, this, &VentanaPrincipal::mostrarAudio);
    connect(menuPrincipal, &MenuPrincipal::instrucciones, this, &VentanaPrincipal::mostrarInstrucciones);
    connect(menuPrincipal, &MenuPrincipal::salir, this, &VentanaPrincipal::close);
    connect(menuPrincipal, &MenuPrincipal::cerrarSesion, this, &VentanaPrincipal::cerrarSesion);
    connect(pantallaInstrucciones, &PantallaInstrucciones::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(pantallaNiveles, &PantallaNiveles::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(pantallaNiveles, &PantallaNiveles::nivelElegido, this, &VentanaPrincipal::jugarNivel);
    connect(pantallaRecords, &PantallaRecords::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(pantallaTienda, &PantallaTienda::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(pantallaAudio, &PantallaAudio::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(pantallaHistoria, &PantallaHistoria::terminada, this, &VentanaPrincipal::terminarHistoria);
    connect(pantallaHistoria, &PantallaHistoria::volver, this, &VentanaPrincipal::mostrarMenu);
    connect(juego, &Juego::salirAlMenu, this, &VentanaPrincipal::mostrarMenu);
}

// iniciar sesion
void VentanaPrincipal::iniciarSesion(const QString &usuario){
    archivos.setUsuario(usuario);
    pantallaNiveles->setUsuario(usuario);
    pantallaTienda->setUsuario(usuario);
    pantallaAudio->setUsuario(usuario);
    juego->setJugador(usuario);
    menuPrincipal->setNombreJugador(usuario);
    mostrarMenu();
}

// cerrar sesion
void VentanaPrincipal::cerrarSesion(){
    pantallaLogin->actualizar();
    setCurrentWidget(pantallaLogin);
}

void VentanaPrincipal::mostrarMenu(){
    juego->detener();
    revisarPartidaGuardada();
    setCurrentWidget(menuPrincipal);
}

// revisar partida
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

// abrir tienda
void VentanaPrincipal::mostrarTienda(){
    pantallaTienda->actualizar();
    setCurrentWidget(pantallaTienda);
}

// abrir audio
void VentanaPrincipal::mostrarAudio(){
    pantallaAudio->actualizar();
    setCurrentWidget(pantallaAudio);
}

void VentanaPrincipal::mostrarInstrucciones(){
    setCurrentWidget(pantallaInstrucciones);
}

// play
void VentanaPrincipal::iniciarJuego(){
    empezarPartida(1, 0);
}

// arcade
void VentanaPrincipal::iniciarArcade(){
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciarArcade();
}

// continuar
void VentanaPrincipal::continuarPartida(){
    QString nombre;
    int nivel = 1;
    int puntaje = 0;
    if(!archivos.cargarPartida(nombre, nivel, puntaje)){
        revisarPartidaGuardada();
        return;
    }
    empezarPartida(nivel, puntaje);
}

// elegir nivel
void VentanaPrincipal::jugarNivel(int numeroNivel){
    empezarPartida(numeroNivel, 0);
}

// historia nivel 1
void VentanaPrincipal::empezarPartida(int numeroNivel, int puntajeInicial){
    if(numeroNivel == 1){
        puntajeDespuesDeHistoria = puntajeInicial;
        setCurrentWidget(pantallaHistoria);
        pantallaHistoria->setFocus();
        return;
    }
    abrirJuego(numeroNivel, puntajeInicial);
}

// fin historia
void VentanaPrincipal::terminarHistoria(){
    abrirJuego(1, puntajeDespuesDeHistoria);
}

void VentanaPrincipal::abrirJuego(int numeroNivel, int puntajeInicial){
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciar(numeroNivel, puntajeInicial);
}
