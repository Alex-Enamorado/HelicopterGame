#include "VentanaPrincipal.h"

using namespace std;

VentanaPrincipal::VentanaPrincipal(QWidget *widgetPadre)
    : QStackedWidget(widgetPadre){
    // Todos tienen como padre a la ventana, Qt los borra al cerrarla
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
    // Lo primero es entrar con una cuenta
    setCurrentWidget(pantallaLogin);

    setFixedSize(1024, 600);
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

// Al entrar, cada parte que guarda datos de la cuenta pasa a usar la carpeta de ese usuario:
// la partida guardada, los niveles desbloqueados, las monedas, las skins, las mejoras y el audio
void VentanaPrincipal::iniciarSesion(const QString &usuario){
    archivos.setUsuario(usuario);
    pantallaNiveles->setUsuario(usuario);
    pantallaTienda->setUsuario(usuario);
    pantallaAudio->setUsuario(usuario);
    juego->setJugador(usuario);
    menuPrincipal->setNombreJugador(usuario);
    mostrarMenu();
}

// Vuelve a la pantalla de entrar para que juegue otra cuenta
void VentanaPrincipal::cerrarSesion(){
    pantallaLogin->actualizar();
    setCurrentWidget(pantallaLogin);
}

void VentanaPrincipal::mostrarMenu(){
    juego->detener();
    revisarPartidaGuardada();
    setCurrentWidget(menuPrincipal);
}

// CONTINUE se habilita solo si la cuenta tiene una partida valida en su partida.txt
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

// Se vuelve a leer opciones.txt porque en la partida se pueden cambiar con M y N
void VentanaPrincipal::mostrarAudio(){
    pantallaAudio->actualizar();
    setCurrentWidget(pantallaAudio);
}

void VentanaPrincipal::mostrarInstrucciones(){
    setCurrentWidget(pantallaInstrucciones);
}

// PLAY: partida nueva desde el nivel 1
void VentanaPrincipal::iniciarJuego(){
    empezarPartida(1, 0);
}

// ARCADE: modo infinito, siempre desde la etapa 1
void VentanaPrincipal::iniciarArcade(){
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciarArcade();
}

// CONTINUE: sigue la partida guardada de la cuenta, con el nivel y el puntaje que tenia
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

// Desde la seleccion de niveles se juega ese nivel con el puntaje en 0
void VentanaPrincipal::jugarNivel(int numeroNivel){
    empezarPartida(numeroNivel, 0);
}

// Antes del nivel 1 se cuenta la historia (desde PLAY, LEVELS o CONTINUE).
// Al reintentar despues de perder no sale, porque eso lo hace el juego sin pasar por aqui
void VentanaPrincipal::empezarPartida(int numeroNivel, int puntajeInicial){
    if(numeroNivel == 1){
        puntajeDespuesDeHistoria = puntajeInicial;
        pantallaHistoria->empezar();
        setCurrentWidget(pantallaHistoria);
        pantallaHistoria->setFocus();
        return;
    }
    abrirJuego(numeroNivel, puntajeInicial);
}

// ENTER con la historia completa: empieza el nivel 1
void VentanaPrincipal::terminarHistoria(){
    abrirJuego(1, puntajeDespuesDeHistoria);
}

void VentanaPrincipal::abrirJuego(int numeroNivel, int puntajeInicial){
    setCurrentWidget(vistaJuego);
    vistaJuego->setFocus();
    juego->iniciar(numeroNivel, puntajeInicial);
}
