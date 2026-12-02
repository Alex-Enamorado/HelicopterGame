#include "MenuPrincipal.h"
#include "Sprites.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPainter>

using namespace std;

namespace{
    // El pack no trae algunos botones, se arman con los mismos colores
    QPushButton *crearBotonConTexto(const QString &texto, QWidget *widgetPadre){
        QPushButton *nuevoBoton = new QPushButton(texto, widgetPadre);
        nuevoBoton->setFixedSize(192, 72);
        nuevoBoton->setFocusPolicy(Qt::NoFocus);
        nuevoBoton->setStyleSheet(
            "QPushButton{"
            "background-color:#1e3270;"
            "border:5px solid #f0c030;"
            "color:#ffffff;"
            "font-family:Consolas;"
            "font-size:19px;"
            "font-weight:bold;"
            "}"
            "QPushButton:disabled{"
            "color:#7080a0;"
            "border-color:#606878;"
            "}"
        );
        nuevoBoton->setCursor(Qt::PointingHandCursor);
        return nuevoBoton;
    }
}

MenuPrincipal::MenuPrincipal(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    // El logo y los botones van a 1.5x para que quepan todos en la ventana
    QLabel *logoDelJuego = new QLabel(this);
    logoDelJuego->setPixmap(cargarSprite(":/ui/logo_00.png", 1.5));

    // Nombre del piloto: se guarda en los records y en la partida
    QLabel *etiquetaNombre = new QLabel("PILOTO:", this);
    etiquetaNombre->setFixedHeight(38);
    etiquetaNombre->setStyleSheet("color:#f0c030; background-color:#101838; border:3px solid #f0c030;"
                                  "font-family:Consolas; font-size:20px; font-weight:bold; padding:0px 8px;");
    campoNombre = new QLineEdit(this);
    campoNombre->setMaxLength(12);
    campoNombre->setFixedSize(220, 38);
    campoNombre->setPlaceholderText("Tu nombre");
    campoNombre->setStyleSheet(
        "QLineEdit{"
        "background-color:#101838;"
        "border:3px solid #f0c030;"
        "color:#ffffff;"
        "font-family:Consolas;"
        "font-size:20px;"
        "padding-left:6px;"
        "}"
    );

    QPushButton *botonJugar = crearBotonConImagen(":/ui/btn_play_00.png", this, 1.5);
    botonContinuar = crearBotonConImagen(":/ui/btn_continue_00.png", this, 1.5);
    QPushButton *botonNiveles = crearBotonConTexto("NIVELES", this);
    QPushButton *botonRecords = crearBotonConTexto("RECORDS", this);
    QPushButton *botonInstrucciones = crearBotonConTexto("INSTRUCCIONES", this);
    QPushButton *botonSalir = crearBotonConImagen(":/ui/btn_exit_00.png", this, 1.5);

    connect(botonJugar, &QPushButton::clicked, this, &MenuPrincipal::jugar);
    connect(botonContinuar, &QPushButton::clicked, this, &MenuPrincipal::continuar);
    connect(botonNiveles, &QPushButton::clicked, this, &MenuPrincipal::niveles);
    connect(botonRecords, &QPushButton::clicked, this, &MenuPrincipal::records);
    connect(botonInstrucciones, &QPushButton::clicked, this, &MenuPrincipal::instrucciones);
    connect(botonSalir, &QPushButton::clicked, this, &MenuPrincipal::salir);

    QHBoxLayout *filaNombre = new QHBoxLayout();
    filaNombre->addStretch(1);
    filaNombre->addWidget(etiquetaNombre);
    filaNombre->addWidget(campoNombre);
    filaNombre->addStretch(1);

    // Botones en una cuadricula de dos columnas
    QGridLayout *cuadricula = new QGridLayout();
    cuadricula->setSpacing(10);
    cuadricula->addWidget(botonJugar, 0, 0);
    cuadricula->addWidget(botonContinuar, 0, 1);
    cuadricula->addWidget(botonNiveles, 1, 0);
    cuadricula->addWidget(botonRecords, 1, 1);
    cuadricula->addWidget(botonInstrucciones, 2, 0);
    cuadricula->addWidget(botonSalir, 2, 1);

    QHBoxLayout *filaBotones = new QHBoxLayout();
    filaBotones->addStretch(1);
    filaBotones->addLayout(cuadricula);
    filaBotones->addStretch(1);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setContentsMargins(0, 10, 0, 10);
    disposicionVertical->setSpacing(8);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(logoDelJuego, 0, Qt::AlignHCenter);
    disposicionVertical->addLayout(filaNombre);
    disposicionVertical->addSpacing(6);
    disposicionVertical->addLayout(filaBotones);
    disposicionVertical->addStretch(1);
}

QString MenuPrincipal::getNombreJugador() const{
    return campoNombre->text();
}

void MenuPrincipal::setNombreJugador(const QString &nombre){
    campoNombre->setText(nombre);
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
