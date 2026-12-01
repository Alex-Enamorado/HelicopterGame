#include "PantallaInstrucciones.h"
#include "Sprites.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QPainter>

using namespace std;

PantallaInstrucciones::PantallaInstrucciones(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    QLabel *titulo = new QLabel("INSTRUCCIONES", this);
    titulo->setStyleSheet(
        "color:#f0c030;"
        "font-family:Consolas;"
        "font-size:44px;"
        "font-weight:bold;"
        "background:transparent;"
    );

    QLabel *textoInstrucciones = new QLabel(this);
    textoInstrucciones->setText(
        "CONTROLES\n"
        "  ESPACIO o FLECHA ARRIBA  Subir (empuje del rotor)\n"
        "  FLECHA ABAJO             Bajar mas rapido\n"
        "  FLECHA IZQUIERDA         Moverse hacia atras\n"
        "  FLECHA DERECHA           Avanzar\n"
        "  X                        Disparar (destruye drones)\n"
        "  P                        Pausa\n"
        "  ENTER                    Siguiente nivel o reintentar\n"
        "  ESC                      Volver al menu\n"
        "\n"
        "OBJETIVO: aterriza sobre el helipad y espera a que suban los civiles.\n"
        "Hay 3 niveles: 5, 10 y 15 civiles, cada uno con su tiempo limite.\n"
        "Evita torres, casas y drones: cada choque quita una vida.\n"
        "Aterriza despacio: si tocas el suelo muy rapido tambien pierdes una vida."
    );
    textoInstrucciones->setStyleSheet(
        "color:#ffffff;"
        "font-family:Consolas;"
        "font-size:19px;"
        "background-color:rgba(16, 24, 56, 225);"
        "border:4px solid #f0c030;"
        "padding:14px;"
    );

    QPushButton *botonVolver = crearBotonConImagen(":/ui/btn_main_menu_00.png", this);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaInstrucciones::volver);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setSpacing(14);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(titulo, 0, Qt::AlignHCenter);
    disposicionVertical->addWidget(textoInstrucciones, 0, Qt::AlignHCenter);
    disposicionVertical->addWidget(botonVolver, 0, Qt::AlignHCenter);
    disposicionVertical->addStretch(1);
}

void PantallaInstrucciones::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}
