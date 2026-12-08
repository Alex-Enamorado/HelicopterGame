#include "PantallaInstrucciones.h"
#include "Sprites.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>

using namespace std;

// Los dos cuadros de texto usan el mismo estilo
QLabel *crearCuadroDeTexto(const QString &texto, QWidget *widgetPadre){
    QLabel *cuadro = new QLabel(texto, widgetPadre);
    cuadro->setFixedWidth(440);
    cuadro->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    cuadro->setStyleSheet(
        "color:#ffffff;"
        "font-family:Consolas;"
        "font-size:16px;"
        "background-color:rgba(16, 24, 56, 235);"
        "border:4px solid #f0c030;"
        "padding:12px;"
    );
    return cuadro;
}

PantallaInstrucciones::PantallaInstrucciones(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    QLabel *titulo = new QLabel("INSTRUCCIONES", this);
    titulo->setStyleSheet(
        "color:#f0c030;"
        "font-family:Consolas;"
        "font-size:40px;"
        "font-weight:bold;"
        "background:transparent;"
    );

    QLabel *textoControles = crearCuadroDeTexto(
        "CONTROLES\n"
        "  ESPACIO o ARRIBA   Subir (empuje del rotor)\n"
        "  ABAJO              Bajar mas rapido\n"
        "  IZQUIERDA          Moverse hacia atras\n"
        "  DERECHA            Avanzar\n"
        "  X                  Disparar (arma del SHOP)\n"
        "  C                  Escudo 5 s (cada 15 s)\n"
        "  P                  Pausa\n"
        "  M / N              Musica / sonidos\n"
        "  ENTER              Seguir o reintentar\n"
        "  ESC                Volver al menu\n"
        "\n"
        "OBJETIVO\n"
        "Aterriza despacio (menos de 400 px/s)\n"
        "sobre el helipad y espera a que suban\n"
        "los civiles. Cada choque, bala, misil,\n"
        "granada o explosion quita una vida; el\n"
        "techo tambien, si llegas a mas de 300 px/s.\n"
        "WIND: fuerza del viento (0 a 3 barras)\n"
        "y la aguja apunta hacia donde empuja.",
        this
    );

    QLabel *textoNiveles = crearCuadroDeTexto(
        "RECOGE EN EL AIRE (tocalos al volar)\n"
        "  Caja AMMO     +15 balas\n"
        "  Bidon rojo    +35% de combustible\n"
        "  Monedas       caen de los enemigos; cada\n"
        "                civil rescatado da 1 mas.\n"
        "                SHOP: skins, arma y escudo.\n"
        "\n"
        "NIVEL 1  Zona Urbana Sitiada\n"
        "  5 civiles, viento en calma.\n"
        "NIVEL 2  Valle de Conflicto\n"
        "  10 civiles, viento, misiles y\n"
        "  combustible limitado.\n"
        "NIVEL 3  Base Enemiga bajo Tormenta\n"
        "  15 civiles, rafagas, artilleria y\n"
        "  tolerancia cero en suelo y techo.\n"
        "ARCADE  Sin fin: ciudad, selva y luego\n"
        "  nieve; cada 3 minutos mas dificil.",
        this
    );

    QHBoxLayout *filaTextos = new QHBoxLayout();
    filaTextos->setSpacing(16);
    filaTextos->addStretch(1);
    filaTextos->addWidget(textoControles);
    filaTextos->addWidget(textoNiveles);
    filaTextos->addStretch(1);

    QPushButton *botonVolver = crearBotonConImagen(":/ui/btn_main_menu_00.png", this, 1.5);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaInstrucciones::volver);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setSpacing(12);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(titulo, 0, Qt::AlignHCenter);
    disposicionVertical->addLayout(filaTextos);
    disposicionVertical->addWidget(botonVolver, 0, Qt::AlignHCenter);
    disposicionVertical->addStretch(1);
}

void PantallaInstrucciones::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}
