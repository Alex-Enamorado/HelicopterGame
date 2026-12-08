#include "PantallaRuleta.h"
#include "Sprites.h"
#include <QVBoxLayout>
#include <QPainter>

using namespace std;

// Estilo de los botones de skins
const QString estiloSkin =
    "QPushButton{background-color:rgba(16, 24, 56, 230); border:3px solid #606878; color:#ffffff;"
    "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}"
    "QPushButton:hover{background-color:#1e3270;}"
    "QPushButton:disabled{color:#7080a0;}";
// La skin que se esta usando lleva el borde dorado
const QString estiloSkinElegida =
    "QPushButton{background-color:#1e3270; border:3px solid #f0c030; color:#f0c030;"
    "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}";

PantallaRuleta::PantallaRuleta(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    QLabel *titulo = new QLabel("RULETA DE SKINS", this);
    titulo->setStyleSheet("color:#f0c030; font-family:Consolas; font-size:40px; font-weight:bold; background:transparent;");

    ruleta = new Ruleta(this);
    connect(ruleta, &Ruleta::premioObtenido, this, &PantallaRuleta::recibirPremio);

    botonGirar = new QPushButton("GIRAR  (" + QString::number(precioGiro) + " monedas)", this);
    botonGirar->setFixedSize(440, 44);
    botonGirar->setCursor(Qt::PointingHandCursor);
    botonGirar->setFocusPolicy(Qt::NoFocus);
    botonGirar->setStyleSheet("QPushButton{background-color:#c83c3c; border:4px solid #f0c030; color:#ffffff;"
                              "font-family:Consolas; font-size:20px; font-weight:bold;}"
                              "QPushButton:hover{background-color:#e05050;}"
                              "QPushButton:disabled{background-color:#606878; color:#c0c8d8;}");
    connect(botonGirar, &QPushButton::clicked, this, &PantallaRuleta::girar);

    textoResultado = new QLabel(this);
    textoResultado->setFixedSize(440, 64);
    textoResultado->setWordWrap(true);
    textoResultado->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:15px;"
                                  "background-color:rgba(16, 24, 56, 240); border:4px solid #f0c030; padding:4px;");

    QLabel *textoSkins = new QLabel("TUS SKINS (las grises todavia no las ganas)", this);
    textoSkins->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:14px; font-weight:bold; background:transparent;");

    botonVolver = crearBotonConImagen(":/ui/btn_main_menu_00.png", this, 1.5);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaRuleta::volver);

    QHBoxLayout *filaMonedas = crearFilaMonedas();
    QGridLayout *cuadriculaSkins = crearCuadriculaSkins();

    // A la derecha de la rueda va todo lo demas, de arriba hacia abajo
    QVBoxLayout *columnaDerecha = new QVBoxLayout();
    columnaDerecha->setSpacing(8);
    columnaDerecha->addLayout(filaMonedas);
    columnaDerecha->addWidget(botonGirar);
    columnaDerecha->addWidget(textoResultado);
    columnaDerecha->addWidget(textoSkins);
    columnaDerecha->addLayout(cuadriculaSkins);
    columnaDerecha->addWidget(botonVolver, 0, Qt::AlignHCenter);

    QHBoxLayout *filaCentral = new QHBoxLayout();
    filaCentral->setSpacing(24);
    filaCentral->addStretch(1);
    filaCentral->addWidget(ruleta);
    filaCentral->addLayout(columnaDerecha);
    filaCentral->addStretch(1);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setContentsMargins(0, 8, 0, 8);
    disposicionVertical->setSpacing(6);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(titulo, 0, Qt::AlignHCenter);
    disposicionVertical->addLayout(filaCentral);
    disposicionVertical->addStretch(1);

    actualizar();
}

// Icono de moneda del HUD y el texto con las monedas que hay
QHBoxLayout *PantallaRuleta::crearFilaMonedas(){
    QLabel *iconoMoneda = new QLabel(this);
    iconoMoneda->setPixmap(cargarSprite(":/ui/hud_coin_00.png"));
    iconoMoneda->setStyleSheet("background:transparent;");
    textoMonedas = new QLabel(this);
    textoMonedas->setStyleSheet("color:#ffdc5a; font-family:Consolas; font-size:24px; font-weight:bold; background:transparent;");

    QHBoxLayout *filaMonedas = new QHBoxLayout();
    filaMonedas->addWidget(iconoMoneda);
    filaMonedas->addWidget(textoMonedas);
    filaMonedas->addStretch(1);
    return filaMonedas;
}

// Un boton por skin con su imagen, en dos columnas, y al final la skin secreta
QGridLayout *PantallaRuleta::crearCuadriculaSkins(){
    QGridLayout *cuadriculaSkins = new QGridLayout();
    cuadriculaSkins->setSpacing(8);
    for(int i = 0; i < cantidadSkins; i++){
        QPixmap imagenSkin = cargarSprite(carpetasSkins[i] + "/idle_00.png", 1);
        botonesSkin[i] = new QPushButton(this);
        botonesSkin[i]->setFixedSize(216, 44);
        botonesSkin[i]->setIcon(QIcon(imagenSkin));
        botonesSkin[i]->setIconSize(QSize(64, 32));
        botonesSkin[i]->setFocusPolicy(Qt::NoFocus);
        botonesSkin[i]->setCursor(Qt::PointingHandCursor);
        // Fila i / 2 y columna i % 2: dos botones por fila
        cuadriculaSkins->addWidget(botonesSkin[i], i / 2, i % 2);
    }
    connect(botonesSkin[0], &QPushButton::clicked, this, &PantallaRuleta::elegirSkin0);
    connect(botonesSkin[1], &QPushButton::clicked, this, &PantallaRuleta::elegirSkin1);
    connect(botonesSkin[2], &QPushButton::clicked, this, &PantallaRuleta::elegirSkin2);
    connect(botonesSkin[3], &QPushButton::clicked, this, &PantallaRuleta::elegirSkin3);
    connect(botonesSkin[4], &QPushButton::clicked, this, &PantallaRuleta::elegirSkin4);
    connect(botonesSkin[5], &QPushButton::clicked, this, &PantallaRuleta::elegirSkin5);
    connect(botonesSkin[6], &QPushButton::clicked, this, &PantallaRuleta::elegirSkin6);

    // Skin secreta: una skin cualquiera toda en negro, siempre bloqueada (no tiene slot, no se puede elegir).
    // El icono se agrega para el modo deshabilitado, asi Qt no lo aclara y se sigue viendo negro
    QPixmap silueta = crearSilueta(cargarSprite(":/helicoptero/idle_00.png", 1));
    QIcon iconoSecreto;
    iconoSecreto.addPixmap(silueta, QIcon::Disabled);
    QPushButton *botonSecreto = new QPushButton("???", this);
    botonSecreto->setFixedSize(216, 44);
    botonSecreto->setIcon(iconoSecreto);
    botonSecreto->setIconSize(QSize(64, 32));
    botonSecreto->setEnabled(false);
    botonSecreto->setStyleSheet("QPushButton{background-color:#787882; border:3px solid #303038; color:#101014;"
                                "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}");
    cuadriculaSkins->addWidget(botonSecreto, cantidadSkins / 2, cantidadSkins % 2);
    return cuadriculaSkins;
}

// Vuelve a leer skins.txt cada vez que se abre la pantalla (las monedas cambian al jugar)
void PantallaRuleta::actualizar(){
    garaje = archivos.leerGaraje();
    textoResultado->setText("Cada giro cuesta " + QString::number(precioGiro) + " monedas. Si sale una skin "
                            "que ya tienes, te devolvemos " + QString::number(devolucionRepetida) + ".");
    mostrarGaraje();
}

void PantallaRuleta::mostrarGaraje(){
    textoMonedas->setText("MONEDAS: " + QString::number(garaje.monedas));
    for(int i = 0; i < cantidadSkins; i++){
        // Qt dibuja gris el boton deshabilitado: asi se ven las skins que faltan
        botonesSkin[i]->setEnabled(garaje.tieneSkin[i]);
        if(i == garaje.skinActual){
            botonesSkin[i]->setText("> " + nombresSkins[i]);
            botonesSkin[i]->setStyleSheet(estiloSkinElegida);
        } else {
            botonesSkin[i]->setText(nombresSkins[i]);
            botonesSkin[i]->setStyleSheet(estiloSkin);
        }
    }
}

// El giro se cobra antes de girar; mientras gira no se puede salir ni volver a girar
void PantallaRuleta::girar(){
    if(ruleta->estaGirando()){
        return;
    }
    garaje = archivos.leerGaraje();
    if(garaje.monedas < precioGiro){
        textoResultado->setText("Te faltan " + QString::number(precioGiro - garaje.monedas)
                                + " monedas. Derriba drones y helicopteros enemigos y recoge sus monedas.");
        return;
    }
    garaje.monedas -= precioGiro;
    archivos.guardarGaraje(garaje);
    mostrarGaraje();
    textoResultado->setText("Girando...");
    botonGirar->setEnabled(false);
    botonVolver->setEnabled(false);
    ruleta->girar();
}

// Slot que recibe la skin donde se detuvo la rueda
void PantallaRuleta::recibirPremio(int skin){
    QString nombre = nombresSkins[skin];
    if(garaje.tieneSkin[skin]){
        garaje.monedas += devolucionRepetida;
        textoResultado->setText("Salio " + nombre + ", pero ya la tenias. Te devolvemos "
                                + QString::number(devolucionRepetida) + " monedas.");
    } else {
        // La skin nueva queda puesta de una vez
        garaje.tieneSkin[skin] = true;
        garaje.skinActual = skin;
        textoResultado->setText("Ganaste la skin " + nombre + "! Ya esta puesta en tu helicoptero.");
    }
    archivos.guardarGaraje(garaje);
    mostrarGaraje();
    botonGirar->setEnabled(true);
    botonVolver->setEnabled(true);
}

void PantallaRuleta::elegirSkin0(){
    elegirSkin(0);
}

void PantallaRuleta::elegirSkin1(){
    elegirSkin(1);
}

void PantallaRuleta::elegirSkin2(){
    elegirSkin(2);
}

void PantallaRuleta::elegirSkin3(){
    elegirSkin(3);
}

void PantallaRuleta::elegirSkin4(){
    elegirSkin(4);
}

void PantallaRuleta::elegirSkin5(){
    elegirSkin(5);
}

void PantallaRuleta::elegirSkin6(){
    elegirSkin(6);
}

// Solo se puede elegir una skin que ya se gano, y no mientras la rueda gira
void PantallaRuleta::elegirSkin(int skin){
    if(ruleta->estaGirando()){
        return;
    }
    if(!garaje.tieneSkin[skin]){
        return;
    }
    garaje.skinActual = skin;
    archivos.guardarGaraje(garaje);
    textoResultado->setText("Ahora vuelas con la skin " + nombresSkins[skin] + ".");
    mostrarGaraje();
}

void PantallaRuleta::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}
