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
    // LEVELS va sobre INSTRUCTIONS: se uso el boton del pack con mas relleno a los lados para que midan lo mismo
    QPushButton *botonNiveles = crearBotonConImagen(":/ui/btn_levels_wide_00.png", this, 1.5);
    QPushButton *botonRecords = crearBotonConImagen(":/ui/btn_records_00.png", this, 1.5);
    QPushButton *botonInstrucciones = crearBotonConImagen(":/ui/btn_instructions_00.png", this, 1.5);
    // SHOP abre la tienda de skins
    QPushButton *botonTienda = crearBotonConImagen(":/ui/btn_shop_00.png", this, 1.5);
    // AUDIO abre la pantalla de musica y efectos
    QPushButton *botonAudio = crearBotonConImagen(":/ui/btn_audio_00.png", this, 1.5);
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

    QHBoxLayout *filaNombre = new QHBoxLayout();
    filaNombre->addStretch(1);
    filaNombre->addWidget(etiquetaNombre);
    filaNombre->addWidget(textoNombre);
    filaNombre->addStretch(1);

    // Los botones van por grupos, una fila para cada uno.
    // Fila 0: las formas de jugar. Fila 1: records, tienda, audio y ayuda.
    // Van en una cuadricula para que las columnas queden alineadas
    QGridLayout *cuadricula = new QGridLayout();
    cuadricula->setSpacing(10);
    cuadricula->addWidget(botonJugar, 0, 0);
    cuadricula->addWidget(botonContinuar, 0, 1);
    cuadricula->addWidget(botonArcade, 0, 2);
    cuadricula->addWidget(botonNiveles, 0, 3);
    cuadricula->addWidget(botonRecords, 1, 0);
    cuadricula->addWidget(botonTienda, 1, 1);
    cuadricula->addWidget(botonAudio, 1, 2);
    cuadricula->addWidget(botonInstrucciones, 1, 3);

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
