#include "PantallaHistoria.h"
#include <QVBoxLayout>
#include <QPainter>
#include <QKeyEvent>

using namespace std;

// Cada cuantos milisegundos aparece una letra nueva
const int milisegundosPorLetra = 30;

PantallaHistoria::PantallaHistoria(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    // Para recibir ENTER, ESPACIO y ESC
    setFocusPolicy(Qt::StrongFocus);

    historia =
        "Hace tres dias que la ciudad esta sitiada.\n"
        "Los puentes cayeron y las calles arden.\n"
        "Cientos de personas esperan en las azoteas\n"
        "a que alguien venga por ellas.\n"
        "\n"
        "Eres el ultimo piloto de rescate de la base.\n"
        "Drones y helicopteros enemigos vigilan el cielo,\n"
        "el combustible escasea y las balas son pocas.\n"
        "\n"
        "Primero la ciudad, despues el valle de la selva\n"
        "y al final la base enemiga, en plena tormenta.\n"
        "Aterriza despacio en cada helipad\n"
        "y lleva a todos a salvo.\n"
        "\n"
        "Ellos cuentan contigo, piloto.";

    // Tamano fijo: asi el texto no se mueve mientras van apareciendo las letras
    textoHistoria = new QLabel(this);
    textoHistoria->setFixedSize(600, 400);
    textoHistoria->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    textoHistoria->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:20px; background:transparent;");

    textoIndicacion = new QLabel("ENTER para continuar   -   ESC para volver al menu", this);
    textoIndicacion->setStyleSheet("color:#f0c030; font-family:Consolas; font-size:16px; background:transparent;");

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setSpacing(20);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(textoHistoria, 0, Qt::AlignHCenter);
    disposicionVertical->addWidget(textoIndicacion, 0, Qt::AlignHCenter);
    disposicionVertical->addStretch(1);

    connect(&temporizadorLetras, &QTimer::timeout, this, &PantallaHistoria::escribirLetra);
}

// Empieza a escribir la historia desde la primera letra
void PantallaHistoria::empezar(){
    letrasVisibles = 0;
    textoHistoria->clear();
    temporizadorLetras.start(milisegundosPorLetra);
}

void PantallaHistoria::escribirLetra(){
    letrasVisibles = letrasVisibles + 1;
    textoHistoria->setText(historia.left(letrasVisibles));
    if(letrasVisibles >= historia.length()){
        temporizadorLetras.stop();
    }
}

// Si la historia todavia se esta escribiendo se muestra completa; si ya esta completa, empieza el nivel
void PantallaHistoria::avanzar(){
    if(letrasVisibles < historia.length()){
        temporizadorLetras.stop();
        letrasVisibles = historia.length();
        textoHistoria->setText(historia);
        return;
    }
    emit terminada();
}

void PantallaHistoria::keyPressEvent(QKeyEvent *eventoTeclado){
    // Al mantener una tecla, Windows repite el evento; esas repeticiones se ignoran
    if(eventoTeclado->isAutoRepeat()){
        return;
    }
    int tecla = eventoTeclado->key();
    // Key_Enter es el ENTER del teclado numerico
    bool sirveParaSeguir = false;
    if(tecla == Qt::Key_Return){
        sirveParaSeguir = true;
    }
    if(tecla == Qt::Key_Enter){
        sirveParaSeguir = true;
    }
    if(tecla == Qt::Key_Space){
        sirveParaSeguir = true;
    }
    if(sirveParaSeguir){
        avanzar();
        return;
    }
    if(tecla == Qt::Key_Escape){
        temporizadorLetras.stop();
        emit volver();
        return;
    }
    QWidget::keyPressEvent(eventoTeclado);
}

void PantallaHistoria::mousePressEvent(QMouseEvent *){
    avanzar();
}

void PantallaHistoria::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), Qt::black);
}
