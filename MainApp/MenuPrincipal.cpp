#include "MenuPrincipal.h"
#include "Sprites.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPainter>

using namespace std;

MenuPrincipal::MenuPrincipal(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    // El logo y los botones van a 1.5x para que quepan todos en la ventana
    QLabel *logoDelJuego = new QLabel(this);
    logoDelJuego->setPixmap(cargarSprite(":/ui/logo_00.png", 1.5));

    // Nombre de la cuenta que inicio sesion: es el que sale en los records
    QLabel *etiquetaNombre = new QLabel("PILOTO:", this);
    etiquetaNombre->setFixedHeight(38);
    etiquetaNombre->setStyleSheet("color:#f0c030; background-color:#101838; border:3px solid #f0c030;"
                                  "font-family:Consolas; font-size:20px; font-weight:bold; padding:0px 8px;");
    textoNombre = new QLabel(this);
    textoNombre->setFixedSize(220, 38);
    textoNombre->setStyleSheet("color:#ffffff; background-color:#101838; border:3px solid #f0c030;"
                               "font-family:Consolas; font-size:20px; padding-left:6px;");

    QPushButton *botonJugar = crearBotonConImagen(":/ui/btn_play_00.png", this, 1.5);
    // El pack no trae boton ARCADE: se armo con sus letras (Herramientas/crear_boton_arcade.ps1)
    QPushButton *botonArcade = crearBotonConImagen(":/ui/btn_arcade_00.png", this, 1.5);
    botonContinuar = crearBotonConImagen(":/ui/btn_continue_00.png", this, 1.5);
    QPushButton *botonNiveles = crearBotonConImagen(":/ui/btn_levels_00.png", this, 1.5);
    QPushButton *botonRecords = crearBotonConImagen(":/ui/btn_records_00.png", this, 1.5);
    // SHOP abre la tienda de skins
    QPushButton *botonTienda = crearBotonConImagen(":/ui/btn_shop_00.png", this, 1.5);
    // Instrucciones (?) y audio (parlante) son iconos chicos en la esquina de arriba a la derecha;
    // el texto de ayuda sale al dejar el mouse encima
    QPushButton *botonInstrucciones = crearBotonConImagen(":/ui/icon_instructions_00.png", this, 1.5);
    botonInstrucciones->setToolTip("Instrucciones");
    QPushButton *botonAudio = crearBotonConImagen(":/ui/icon_audio_00.png", this, 1.5);
    botonAudio->setToolTip("Audio: musica y efectos");
    QPushButton *botonSalir = crearBotonConImagen(":/ui/btn_exit_00.png", this, 1.5);
    // LOGOUT cierra la sesion y vuelve a la pantalla de entrar
    QPushButton *botonCerrarSesion = crearBotonConImagen(":/ui/btn_logout_00.png", this, 1.5);

    connect(botonJugar, &QPushButton::clicked, this, &MenuPrincipal::jugar);
    connect(botonArcade, &QPushButton::clicked, this, &MenuPrincipal::arcade);
    connect(botonContinuar, &QPushButton::clicked, this, &MenuPrincipal::continuar);
    connect(botonNiveles, &QPushButton::clicked, this, &MenuPrincipal::niveles);
    connect(botonRecords, &QPushButton::clicked, this, &MenuPrincipal::records);
    connect(botonInstrucciones, &QPushButton::clicked, this, &MenuPrincipal::instrucciones);
    connect(botonTienda, &QPushButton::clicked, this, &MenuPrincipal::tienda);
    connect(botonAudio, &QPushButton::clicked, this, &MenuPrincipal::audio);
    connect(botonSalir, &QPushButton::clicked, this, &MenuPrincipal::salir);
    connect(botonCerrarSesion, &QPushButton::clicked, this, &MenuPrincipal::cerrarSesion);

    // Esquina de arriba a la derecha: los dos iconos chicos
    QHBoxLayout *filaIconos = new QHBoxLayout();
    filaIconos->setContentsMargins(0, 0, 14, 0);
    filaIconos->setSpacing(8);
    filaIconos->addStretch(1);
    filaIconos->addWidget(botonInstrucciones);
    filaIconos->addWidget(botonAudio);

    QHBoxLayout *filaNombre = new QHBoxLayout();
    filaNombre->addStretch(1);
    filaNombre->addWidget(etiquetaNombre);
    filaNombre->addWidget(textoNombre);
    filaNombre->addStretch(1);

    // Los botones grandes van en una cuadricula de tres columnas.
    // Fila 0: las formas de jugar. Fila 1: niveles, records y tienda
    QGridLayout *cuadricula = new QGridLayout();
    cuadricula->setSpacing(10);
    cuadricula->addWidget(botonJugar, 0, 0);
    cuadricula->addWidget(botonContinuar, 0, 1);
    cuadricula->addWidget(botonArcade, 0, 2);
    cuadricula->addWidget(botonNiveles, 1, 0);
    cuadricula->addWidget(botonRecords, 1, 1);
    cuadricula->addWidget(botonTienda, 1, 2);

    QHBoxLayout *filaBotones = new QHBoxLayout();
    filaBotones->addStretch(1);
    filaBotones->addLayout(cuadricula);
    filaBotones->addStretch(1);

    // Ultima fila, un poco separada: cerrar la sesion o salir del juego
    QHBoxLayout *filaSalir = new QHBoxLayout();
    filaSalir->setSpacing(10);
    filaSalir->addStretch(1);
    filaSalir->addWidget(botonCerrarSesion);
    filaSalir->addWidget(botonSalir);
    filaSalir->addStretch(1);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setContentsMargins(0, 10, 0, 10);
    disposicionVertical->setSpacing(8);
    disposicionVertical->addLayout(filaIconos);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(logoDelJuego, 0, Qt::AlignHCenter);
    disposicionVertical->addLayout(filaNombre);
    disposicionVertical->addSpacing(6);
    disposicionVertical->addLayout(filaBotones);
    disposicionVertical->addSpacing(10);
    disposicionVertical->addLayout(filaSalir);
    disposicionVertical->addStretch(1);
}

void MenuPrincipal::setNombreJugador(const QString &nombre){
    textoNombre->setText(nombre);
}

// CONTINUE solo se puede usar si hay una partida guardada (Qt lo dibuja gris si no)
void MenuPrincipal::setPuedeContinuar(bool hayPartida){
    botonContinuar->setEnabled(hayPartida);
}

void MenuPrincipal::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    // El fondo mide 540 de alto; la franja de arriba se pinta del color del cielo
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}
