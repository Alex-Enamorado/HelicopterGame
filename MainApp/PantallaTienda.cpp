#include "PantallaTienda.h"
#include "Sprites.h"
#include <QPainter>

using namespace std;

// estilos botones
const QString estiloComprado =
    "QPushButton{background-color:rgba(16, 24, 56, 230); border:3px solid #606878; color:#ffffff;"
    "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}"
    "QPushButton:hover{background-color:#1e3270;}";
const QString estiloCompradoSeleccionado =
    "QPushButton{background-color:rgba(16, 24, 56, 230); border:3px solid #ffffff; color:#ffffff;"
    "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}"
    "QPushButton:hover{background-color:#1e3270;}";
const QString estiloSinComprar =
    "QPushButton{background-color:rgba(16, 24, 56, 230); border:3px solid #606878; color:#7080a0;"
    "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}"
    "QPushButton:hover{background-color:#1e3270;}";
const QString estiloSinComprarSeleccionado =
    "QPushButton{background-color:rgba(16, 24, 56, 230); border:3px solid #ffffff; color:#7080a0;"
    "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}"
    "QPushButton:hover{background-color:#1e3270;}";
// en uso
const QString estiloEnUso =
    "QPushButton{background-color:#1e3270; border:3px solid #f0c030; color:#f0c030;"
    "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}";
// skin secreta
const QString estiloSecreto =
    "QPushButton{background-color:#787882; border:3px solid #303038; color:#101014;"
    "font-family:Consolas; font-size:16px; font-weight:bold; text-align:left; padding-left:6px;}";

PantallaTienda::PantallaTienda(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    QLabel *titulo = new QLabel("SHOP DE SKINS Y MEJORAS", this);
    titulo->setStyleSheet("color:#f0c030; font-family:Consolas; font-size:40px; font-weight:bold; background:transparent;");

    textoMensaje = new QLabel(this);
    textoMensaje->setFixedSize(440, 64);
    textoMensaje->setWordWrap(true);
    textoMensaje->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:15px;"
                                "background-color:rgba(16, 24, 56, 240); border:4px solid #f0c030; padding:4px;");

    QLabel *textoSkins = new QLabel("SKINS (toca una para verla; las grises se compran)", this);
    textoSkins->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:14px; font-weight:bold;"
                              "background-color:rgba(16, 24, 56, 230); padding:2px 4px;");

    QPushButton *botonVolver = crearBotonConImagen(":/ui/btn_main_menu_00.png", this, 1.5);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaTienda::volver);

    QVBoxLayout *columnaIzquierda = crearVistaPrevia();
    QHBoxLayout *filaMonedas = crearFilaMonedas();
    QGridLayout *cuadriculaSkins = crearCuadriculaSkins();

    // columna derecha
    QVBoxLayout *columnaDerecha = new QVBoxLayout();
    columnaDerecha->setSpacing(8);
    columnaDerecha->addLayout(filaMonedas);
    columnaDerecha->addWidget(textoMensaje);
    columnaDerecha->addWidget(textoSkins);
    columnaDerecha->addLayout(cuadriculaSkins);
    columnaDerecha->addWidget(botonVolver, 0, Qt::AlignHCenter);

    QHBoxLayout *filaCentral = new QHBoxLayout();
    filaCentral->setSpacing(24);
    filaCentral->addStretch(1);
    filaCentral->addLayout(columnaIzquierda);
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

// vista previa
QVBoxLayout *PantallaTienda::crearVistaPrevia(){
    vistaPrevia = new QLabel(this);
    vistaPrevia->setFixedSize(380, 200);
    vistaPrevia->setAlignment(Qt::AlignCenter);
    vistaPrevia->setStyleSheet("background-color:rgba(16, 24, 56, 230); border:4px solid #f0c030;");

    textoSkinMostrada = new QLabel(this);
    textoSkinMostrada->setFixedSize(380, 60);
    textoSkinMostrada->setAlignment(Qt::AlignCenter);
    textoSkinMostrada->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:20px; font-weight:bold;"
                                     "background-color:rgba(16, 24, 56, 230);");

    botonAccion = new QPushButton(this);
    botonAccion->setFixedSize(380, 48);
    botonAccion->setCursor(Qt::PointingHandCursor);
    botonAccion->setFocusPolicy(Qt::NoFocus);
    botonAccion->setStyleSheet("QPushButton{background-color:#c83c3c; border:4px solid #f0c030; color:#ffffff;"
                               "font-family:Consolas; font-size:20px; font-weight:bold;}"
                               "QPushButton:hover{background-color:#e05050;}"
                               "QPushButton:disabled{background-color:#606878; color:#c0c8d8;}");
    connect(botonAccion, &QPushButton::clicked, this, &PantallaTienda::comprarOUsar);

    QLabel *textoMejoras = new QLabel("MEJORAS (toca una para verla)", this);
    textoMejoras->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:14px; font-weight:bold;"
                                "background-color:rgba(16, 24, 56, 230); padding:2px 4px;");
    QHBoxLayout *filaMejoras = crearFilaMejoras();

    QVBoxLayout *columna = new QVBoxLayout();
    columna->setSpacing(8);
    columna->addWidget(vistaPrevia);
    columna->addWidget(textoSkinMostrada);
    columna->addWidget(botonAccion);
    columna->addWidget(textoMejoras);
    columna->addLayout(filaMejoras);
    columna->addStretch(1);
    return columna;
}

// mejoras
QHBoxLayout *PantallaTienda::crearFilaMejoras(){
    QHBoxLayout *filaMejoras = new QHBoxLayout();
    filaMejoras->setSpacing(8);
    for(int i = 0; i < cantidadMejoras; i++){
        botonesMejora[i] = new QPushButton(this);
        botonesMejora[i]->setFixedSize(186, 86);
        botonesMejora[i]->setIconSize(QSize(64, 76));
        botonesMejora[i]->setFocusPolicy(Qt::NoFocus);
        botonesMejora[i]->setCursor(Qt::PointingHandCursor);
        filaMejoras->addWidget(botonesMejora[i]);
    }
    connect(botonesMejora[0], &QPushButton::clicked, this, &PantallaTienda::mostrarMejora0);
    connect(botonesMejora[1], &QPushButton::clicked, this, &PantallaTienda::mostrarMejora1);
    return filaMejoras;
}

// monedas
QHBoxLayout *PantallaTienda::crearFilaMonedas(){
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

// botones skins
QGridLayout *PantallaTienda::crearCuadriculaSkins(){
    QGridLayout *cuadriculaSkins = new QGridLayout();
    cuadriculaSkins->setSpacing(8);
    // dos columnas
    int fila = 0;
    int columna = 0;
    for(int i = 0; i < cantidadSkins; i++){
        QPixmap imagenSkin = cargarSprite(carpetasSkins[i] + "/idle_00.png", 1);
        botonesSkin[i] = new QPushButton(this);
        botonesSkin[i]->setFixedSize(216, 44);
        botonesSkin[i]->setIcon(QIcon(imagenSkin));
        botonesSkin[i]->setIconSize(QSize(64, 32));
        botonesSkin[i]->setFocusPolicy(Qt::NoFocus);
        botonesSkin[i]->setCursor(Qt::PointingHandCursor);
        cuadriculaSkins->addWidget(botonesSkin[i], fila, columna);
        columna++;
        if(columna == 2){
            columna = 0;
            fila++;
        }
    }
    connect(botonesSkin[0], &QPushButton::clicked, this, &PantallaTienda::mostrarSkin0);
    connect(botonesSkin[1], &QPushButton::clicked, this, &PantallaTienda::mostrarSkin1);
    connect(botonesSkin[2], &QPushButton::clicked, this, &PantallaTienda::mostrarSkin2);
    connect(botonesSkin[3], &QPushButton::clicked, this, &PantallaTienda::mostrarSkin3);
    connect(botonesSkin[4], &QPushButton::clicked, this, &PantallaTienda::mostrarSkin4);
    connect(botonesSkin[5], &QPushButton::clicked, this, &PantallaTienda::mostrarSkin5);
    connect(botonesSkin[6], &QPushButton::clicked, this, &PantallaTienda::mostrarSkin6);

    // skin secreta
    QPixmap silueta = crearSilueta(cargarSprite(":/helicoptero/idle_00.png", 1), QColor(0, 0, 0));
    QPushButton *botonSecreto = new QPushButton("???", this);
    botonSecreto->setFixedSize(216, 44);
    botonSecreto->setIcon(QIcon(silueta));
    botonSecreto->setIconSize(QSize(64, 32));
    botonSecreto->setFocusPolicy(Qt::NoFocus);
    botonSecreto->setStyleSheet(estiloSecreto);
    cuadriculaSkins->addWidget(botonSecreto, fila, columna);
    return cuadriculaSkins;
}

// al abrir
void PantallaTienda::actualizar(){
    garaje = archivos.leerGaraje();
    skinMostrada = garaje.skinActual;
    mejoraMostrada = -1;
    textoMensaje->setText("Toca una skin o una mejora para verla. Ganas monedas rescatando civiles "
                          "y derribando enemigos.");
    mostrarGaraje();
}

// redibujar
void PantallaTienda::mostrarGaraje(){
    textoMonedas->setText("MONEDAS: " + QString::number(garaje.monedas));
    mostrarBotonesSkins();
    mostrarBotonesMejoras();
    mostrarVistaPrevia();
    mostrarBotonAccion();
}

// botones skins
void PantallaTienda::mostrarBotonesSkins(){
    for(int i = 0; i < cantidadSkins; i++){
        // seleccionada
        bool seleccionada = false;
        if(mejoraMostrada == -1){
            if(i == skinMostrada){
                seleccionada = true;
            }
        }

        if(i == garaje.skinActual){
            botonesSkin[i]->setText("> " + nombresSkins[i]);
            botonesSkin[i]->setStyleSheet(estiloEnUso);
        } else if(garaje.tieneSkin[i]){
            botonesSkin[i]->setText(nombresSkins[i]);
            if(seleccionada){
                botonesSkin[i]->setStyleSheet(estiloCompradoSeleccionado);
            } else {
                botonesSkin[i]->setStyleSheet(estiloComprado);
            }
        } else {
            // precio
            botonesSkin[i]->setText(nombresSkins[i] + "  " + QString::number(preciosSkins[i]));
            if(seleccionada){
                botonesSkin[i]->setStyleSheet(estiloSinComprarSeleccionado);
            } else {
                botonesSkin[i]->setStyleSheet(estiloSinComprar);
            }
        }
    }
}

// botones mejoras
void PantallaTienda::mostrarBotonesMejoras(){
    for(int i = 0; i < cantidadMejoras; i++){
        // seleccionada
        bool seleccionada = false;
        if(i == mejoraMostrada){
            seleccionada = true;
        }

        QString texto = nombresMejoras[i] + "\nTecla " + teclasMejoras[i] + "\n";
        if(garaje.tieneMejora[i]){
            botonesMejora[i]->setText(texto + "COMPRADA");
            QPixmap tarjeta = cargarSprite(tarjetasMejoras[i] + "_00.png", 1);
            botonesMejora[i]->setIcon(QIcon(tarjeta));
            if(seleccionada){
                botonesMejora[i]->setStyleSheet(estiloCompradoSeleccionado);
            } else {
                botonesMejora[i]->setStyleSheet(estiloComprado);
            }
        } else {
            botonesMejora[i]->setText(texto + QString::number(preciosMejoras[i]) + " monedas");
            QPixmap tarjeta = cargarSprite(tarjetasMejoras[i] + "_02.png", 1);
            botonesMejora[i]->setIcon(QIcon(tarjeta));
            if(seleccionada){
                botonesMejora[i]->setStyleSheet(estiloSinComprarSeleccionado);
            } else {
                botonesMejora[i]->setStyleSheet(estiloSinComprar);
            }
        }
    }
}

// vista previa
void PantallaTienda::mostrarVistaPrevia(){
    if(mejoraMostrada != -1){
        vistaPrevia->setPixmap(cargarSprite(tarjetasMejoras[mejoraMostrada] + "_01.png", 2));
        QString texto = nombresMejoras[mejoraMostrada] + " (tecla " + teclasMejoras[mejoraMostrada] + ")\n";
        if(garaje.tieneMejora[mejoraMostrada]){
            texto += "Ya es tuya";
        } else {
            texto += "Precio: " + QString::number(preciosMejoras[mejoraMostrada]) + " monedas";
        }
        textoSkinMostrada->setText(texto);
        return;
    }

    QPixmap imagen = cargarSprite(carpetasSkins[skinMostrada] + "/idle_00.png", 4);
    vistaPrevia->setPixmap(imagen);

    QString texto = nombresSkins[skinMostrada] + "\n";
    if(garaje.tieneSkin[skinMostrada]){
        texto += "Ya es tuya";
    } else {
        texto += "Precio: " + QString::number(preciosSkins[skinMostrada]) + " monedas";
    }
    textoSkinMostrada->setText(texto);
}

// texto boton
void PantallaTienda::mostrarBotonAccion(){
    if(mejoraMostrada != -1){
        if(garaje.tieneMejora[mejoraMostrada]){
            botonAccion->setText("YA ES TUYA");
            botonAccion->setEnabled(false);
        } else {
            botonAccion->setText("COMPRAR  (" + QString::number(preciosMejoras[mejoraMostrada]) + " monedas)");
            botonAccion->setEnabled(true);
        }
        return;
    }

    if(skinMostrada == garaje.skinActual){
        botonAccion->setText("EN USO");
        botonAccion->setEnabled(false);
    } else if(garaje.tieneSkin[skinMostrada]){
        botonAccion->setText("USAR");
        botonAccion->setEnabled(true);
    } else {
        botonAccion->setText("COMPRAR  (" + QString::number(preciosSkins[skinMostrada]) + " monedas)");
        botonAccion->setEnabled(true);
    }
}

void PantallaTienda::mostrarSkin0(){
    mostrarSkin(0);
}

void PantallaTienda::mostrarSkin1(){
    mostrarSkin(1);
}

void PantallaTienda::mostrarSkin2(){
    mostrarSkin(2);
}

void PantallaTienda::mostrarSkin3(){
    mostrarSkin(3);
}

void PantallaTienda::mostrarSkin4(){
    mostrarSkin(4);
}

void PantallaTienda::mostrarSkin5(){
    mostrarSkin(5);
}

void PantallaTienda::mostrarSkin6(){
    mostrarSkin(6);
}

void PantallaTienda::mostrarMejora0(){
    mostrarMejora(0);
}

void PantallaTienda::mostrarMejora1(){
    mostrarMejora(1);
}

// descripcion
QString PantallaTienda::descripcionMejora(int mejora) const{
    if(mejora == mejoraArma){
        return "Dispara con X (gasta balas).";
    }
    return "Con C prendes una burbuja que te protege " + QString::number(duracionEscudo)
           + " s; se puede usar cada " + QString::number(recargaEscudo) + " s.";
}

// ver mejora
void PantallaTienda::mostrarMejora(int mejora){
    mejoraMostrada = mejora;
    QString nombre = nombresMejoras[mejora];
    if(garaje.tieneMejora[mejora]){
        textoMensaje->setText("Ya tienes el " + nombre + ". " + descripcionMejora(mejora));
    } else {
        QString precio = QString::number(preciosMejoras[mejora]);
        QString monedas = QString::number(garaje.monedas);
        textoMensaje->setText("El " + nombre + " cuesta " + precio + " monedas (tienes " + monedas + "). "
                              + descripcionMejora(mejora));
    }
    mostrarGaraje();
}

// ver skin
void PantallaTienda::mostrarSkin(int skin){
    skinMostrada = skin;
    mejoraMostrada = -1;
    QString nombre = nombresSkins[skin];
    if(skin == garaje.skinActual){
        textoMensaje->setText("Ya vuelas con la skin " + nombre + ".");
    } else if(garaje.tieneSkin[skin]){
        textoMensaje->setText("La skin " + nombre + " ya es tuya. Toca USAR para ponertela.");
    } else {
        QString precio = QString::number(preciosSkins[skin]);
        QString monedas = QString::number(garaje.monedas);
        textoMensaje->setText("La skin " + nombre + " cuesta " + precio + " monedas. Tienes " + monedas + ".");
    }
    mostrarGaraje();
}

// comprar o usar
void PantallaTienda::comprarOUsar(){
    if(mejoraMostrada != -1){
        comprarMejora();
        return;
    }

    int skin = skinMostrada;
    QString nombre = nombresSkins[skin];
    if(garaje.tieneSkin[skin]){
        garaje.skinActual = skin;
        archivos.guardarGaraje(garaje);
        textoMensaje->setText("Ahora vuelas con la skin " + nombre + ".");
        mostrarGaraje();
        return;
    }

    int precio = preciosSkins[skin];
    if(garaje.monedas < precio){
        int faltan = precio - garaje.monedas;
        textoMensaje->setText("Te faltan " + QString::number(faltan) + " monedas. Rescata civiles y "
                              "derriba enemigos para juntar mas.");
        return;
    }

    // cobrar
    garaje.monedas = garaje.monedas - precio;
    garaje.tieneSkin[skin] = true;
    garaje.skinActual = skin;
    archivos.guardarGaraje(garaje);
    textoMensaje->setText("Compraste la skin " + nombre + " por " + QString::number(precio)
                          + " monedas. Ya esta puesta en tu helicoptero.");
    mostrarGaraje();
}

// comprar mejora
void PantallaTienda::comprarMejora(){
    int mejora = mejoraMostrada;
    if(garaje.tieneMejora[mejora]){
        return;
    }
    QString nombre = nombresMejoras[mejora];
    int precio = preciosMejoras[mejora];
    if(garaje.monedas < precio){
        int faltan = precio - garaje.monedas;
        textoMensaje->setText("Te faltan " + QString::number(faltan) + " monedas para el " + nombre
                              + ". Rescata civiles y derriba enemigos para juntar mas.");
        return;
    }

    garaje.monedas = garaje.monedas - precio;
    garaje.tieneMejora[mejora] = true;
    archivos.guardarGaraje(garaje);
    textoMensaje->setText("Compraste el " + nombre + " por " + QString::number(precio) + " monedas. "
                          + descripcionMejora(mejora));
    mostrarGaraje();
}

void PantallaTienda::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}

// cuenta
void PantallaTienda::setUsuario(const QString &usuario){
    archivos.setUsuario(usuario);
}
