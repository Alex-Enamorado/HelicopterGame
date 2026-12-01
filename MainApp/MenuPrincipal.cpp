#include "MenuPrincipal.h"
#include "Sprites.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QPainter>
#include <QIcon>

using namespace std;

namespace{
    QPushButton *crearBotonConImagen(const QString &rutaImagen, QWidget *widgetPadre){
        QPixmap imagenBoton = cargarSprite(rutaImagen);

        QPushButton *nuevoBoton = new QPushButton(widgetPadre);
        nuevoBoton->setIcon(QIcon(imagenBoton));
        nuevoBoton->setIconSize(imagenBoton.size());
        nuevoBoton->setFixedSize(imagenBoton.size());
        nuevoBoton->setFlat(true);
        nuevoBoton->setFocusPolicy(Qt::NoFocus);
        nuevoBoton->setStyleSheet("QPushButton{border:none;background:transparent;}");
        nuevoBoton->setCursor(Qt::PointingHandCursor);
        return nuevoBoton;
    }

    // El pack no trae boton de instrucciones, se arma uno con los mismos colores
    QPushButton *crearBotonConTexto(const QString &texto, QWidget *widgetPadre){
        QPushButton *nuevoBoton = new QPushButton(texto, widgetPadre);
        nuevoBoton->setFixedSize(256, 90);
        nuevoBoton->setFocusPolicy(Qt::NoFocus);
        nuevoBoton->setStyleSheet(
            "QPushButton{"
            "background-color:#1e3270;"
            "border:6px solid #f0c030;"
            "color:#ffffff;"
            "font-family:Consolas;"
            "font-size:24px;"
            "font-weight:bold;"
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

    QLabel *logoDelJuego = new QLabel(this);
    logoDelJuego->setPixmap(cargarSprite(":/ui/logo_00.png"));

    QPushButton *botonJugar = crearBotonConImagen(":/ui/btn_play_00.png", this);
    QPushButton *botonInstrucciones = crearBotonConTexto("INSTRUCCIONES", this);
    QPushButton *botonSalir = crearBotonConImagen(":/ui/btn_exit_00.png", this);

    connect(botonJugar, &QPushButton::clicked, this, &MenuPrincipal::jugar);
    connect(botonInstrucciones, &QPushButton::clicked, this, &MenuPrincipal::instrucciones);
    connect(botonSalir, &QPushButton::clicked, this, &MenuPrincipal::salir);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setContentsMargins(0, 10, 0, 10);
    disposicionVertical->setSpacing(8);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(logoDelJuego, 0, Qt::AlignHCenter);
    disposicionVertical->addSpacing(10);
    disposicionVertical->addWidget(botonJugar, 0, Qt::AlignHCenter);
    disposicionVertical->addWidget(botonInstrucciones, 0, Qt::AlignHCenter);
    disposicionVertical->addWidget(botonSalir, 0, Qt::AlignHCenter);
    disposicionVertical->addStretch(1);
}

void MenuPrincipal::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    // El fondo mide 540 de alto; la franja de arriba se pinta del color del cielo
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}
