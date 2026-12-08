#include "PantallaNiveles.h"
#include "Sprites.h"
#include "Nivel.h"
#include "Hud.h"
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>

using namespace std;

PantallaNiveles::PantallaNiveles(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    QLabel *titulo = new QLabel("SELECCIONAR NIVEL", this);
    titulo->setStyleSheet("color:#f0c030; font-family:Consolas; font-size:40px; font-weight:bold; background:transparent;");

    QHBoxLayout *filaNiveles = new QHBoxLayout();
    filaNiveles->setSpacing(20);
    filaNiveles->addStretch(1);
    for(int i = 0; i < cantidadNiveles; i++){
        botonesNivel[i] = new QPushButton(this);
        botonesNivel[i]->setFixedSize(290, 160);
        botonesNivel[i]->setFocusPolicy(Qt::NoFocus);
        botonesNivel[i]->setCursor(Qt::PointingHandCursor);
        botonesNivel[i]->setStyleSheet(
            "QPushButton{"
            "background-color:rgba(16, 24, 56, 230);"
            "border:5px solid #f0c030;"
            "color:#ffffff;"
            "font-family:Consolas;"
            "font-size:18px;"
            "font-weight:bold;"
            "}"
            "QPushButton:hover{ background-color:#1e3270; }"
            "QPushButton:disabled{ color:#7080a0; border-color:#606878; }"
        );
        filaNiveles->addWidget(botonesNivel[i]);
    }
    filaNiveles->addStretch(1);

    // Sin lambdas: un slot por boton
    connect(botonesNivel[0], &QPushButton::clicked, this, &PantallaNiveles::elegirNivel1);
    connect(botonesNivel[1], &QPushButton::clicked, this, &PantallaNiveles::elegirNivel2);
    connect(botonesNivel[2], &QPushButton::clicked, this, &PantallaNiveles::elegirNivel3);

    QPushButton *botonVolver = crearBotonConImagen(":/ui/btn_main_menu_00.png", this, 1.5);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaNiveles::volver);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setSpacing(24);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(titulo, 0, Qt::AlignHCenter);
    disposicionVertical->addLayout(filaNiveles);
    disposicionVertical->addWidget(botonVolver, 0, Qt::AlignHCenter);
    disposicionVertical->addStretch(1);

    actualizar();
}

// Vuelve a leer progreso.txt y tiempos.txt cada vez que se abre la pantalla
void PantallaNiveles::actualizar(){
    int nivelDesbloqueado = archivos.leerNivelDesbloqueado();
    Nivel datosNivel;
    for(int i = 0; i < cantidadNiveles; i++){
        int numero = i + 1;
        datosNivel.cargar(numero);
        QString texto = "NIVEL " + QString::number(numero) + "\n" + datosNivel.getNombre() + "\n\n";
        if(numero <= nivelDesbloqueado){
            QString nombre;
            double segundos = 0;
            if(archivos.leerMejorTiempo(numero, nombre, segundos)){
                texto += "Mejor: " + Hud::formatearTiempo(segundos) + " " + nombre;
            } else {
                texto += "Mejor: --:--";
            }
            botonesNivel[i]->setEnabled(true);
        } else {
            texto += "BLOQUEADO\nGana el nivel " + QString::number(numero - 1);
            botonesNivel[i]->setEnabled(false);
        }
        botonesNivel[i]->setText(texto);
    }
}

void PantallaNiveles::elegirNivel1(){
    emit nivelElegido(1);
}

void PantallaNiveles::elegirNivel2(){
    emit nivelElegido(2);
}

void PantallaNiveles::elegirNivel3(){
    emit nivelElegido(3);
}

void PantallaNiveles::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}

// Los niveles desbloqueados son de cada cuenta (progreso.txt en su carpeta)
void PantallaNiveles::setUsuario(const QString &usuario){
    archivos.setUsuario(usuario);
}
