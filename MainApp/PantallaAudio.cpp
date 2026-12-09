#include "PantallaAudio.h"
#include "Sprites.h"
#include "Constantes.h"
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QPainter>

using namespace std;

PantallaAudio::PantallaAudio(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    QLabel *titulo = new QLabel("AUDIO", this);
    titulo->setStyleSheet("color:#f0c030; font-family:Consolas; font-size:40px; font-weight:bold; background:transparent;");

    // Mismo panel que las otras pantallas; el #panelAudio hace que el borde no se pase a lo de adentro
    QFrame *panel = new QFrame(this);
    panel->setObjectName("panelAudio");
    panel->setStyleSheet("QFrame#panelAudio{background-color:rgba(16, 24, 56, 240); border:4px solid #f0c030;}");

    // MUSIC ON/OFF y SOUND ON/OFF cambian de imagen en mostrarOpciones()
    botonMusica = crearBotonConImagen(":/ui/btn_music_on_00.png", panel, 1.5);
    botonEfectos = crearBotonConImagen(":/ui/btn_sound_on_00.png", panel, 1.5);
    QPushButton *botonBajarMusica = crearBotonConImagen(":/ui/icon_volume_down_00.png", panel, 1.5);
    QPushButton *botonSubirMusica = crearBotonConImagen(":/ui/icon_volume_up_00.png", panel, 1.5);
    QPushButton *botonBajarEfectos = crearBotonConImagen(":/ui/icon_volume_down_00.png", panel, 1.5);
    QPushButton *botonSubirEfectos = crearBotonConImagen(":/ui/icon_volume_up_00.png", panel, 1.5);

    // Barra de volumen: una imagen distinta para cada cantidad de rayitas (0 a 5)
    barraMusica = new QLabel(panel);
    barraEfectos = new QLabel(panel);

    QLabel *ayuda = new QLabel("En la partida: M prende o apaga la musica y N los efectos", panel);
    ayuda->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:15px; background:transparent;");

    QPushButton *botonVolver = crearBotonConImagen(":/ui/btn_main_menu_00.png", this, 1.5);

    connect(botonMusica, &QPushButton::clicked, this, &PantallaAudio::cambiarMusica);
    connect(botonEfectos, &QPushButton::clicked, this, &PantallaAudio::cambiarEfectos);
    connect(botonBajarMusica, &QPushButton::clicked, this, &PantallaAudio::bajarMusica);
    connect(botonSubirMusica, &QPushButton::clicked, this, &PantallaAudio::subirMusica);
    connect(botonBajarEfectos, &QPushButton::clicked, this, &PantallaAudio::bajarEfectos);
    connect(botonSubirEfectos, &QPushButton::clicked, this, &PantallaAudio::subirEfectos);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaAudio::irAlMenu);

    // Una fila para la musica y otra para los efectos: boton, -, barra y +
    QGridLayout *cuadricula = new QGridLayout();
    cuadricula->setHorizontalSpacing(14);
    cuadricula->setVerticalSpacing(16);
    cuadricula->addWidget(botonMusica, 0, 0);
    cuadricula->addWidget(botonBajarMusica, 0, 1);
    cuadricula->addWidget(barraMusica, 0, 2);
    cuadricula->addWidget(botonSubirMusica, 0, 3);
    cuadricula->addWidget(botonEfectos, 1, 0);
    cuadricula->addWidget(botonBajarEfectos, 1, 1);
    cuadricula->addWidget(barraEfectos, 1, 2);
    cuadricula->addWidget(botonSubirEfectos, 1, 3);

    QVBoxLayout *disposicionPanel = new QVBoxLayout(panel);
    disposicionPanel->setContentsMargins(28, 24, 28, 18);
    disposicionPanel->setSpacing(16);
    disposicionPanel->addLayout(cuadricula);
    disposicionPanel->addWidget(ayuda, 0, Qt::AlignHCenter);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setSpacing(18);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(titulo, 0, Qt::AlignHCenter);
    disposicionVertical->addWidget(panel, 0, Qt::AlignHCenter);
    disposicionVertical->addWidget(botonVolver, 0, Qt::AlignHCenter);
    disposicionVertical->addStretch(1);

    mostrarOpciones();
}

// Al entrar, todo lo que se guarde va a opciones.txt de esa cuenta
void PantallaAudio::setUsuario(const QString &usuario){
    archivos.setUsuario(usuario);
}

// Cada vez que se abre: lee opciones.txt, lo pone en los sonidos de prueba y empieza la musica
void PantallaAudio::actualizar(){
    opciones = archivos.leerOpciones();
    sonidos.setMusicaActiva(opciones.musica);
    sonidos.setEfectosActivos(opciones.efectos);
    sonidos.setVolumenMusica(opciones.volumenMusica);
    sonidos.setVolumenEfectos(opciones.volumenEfectos);
    sonidos.detenerMusica();
    sonidos.iniciarMusica();
    mostrarOpciones();
}

// Pone en los botones y en las barras lo que dice opciones
void PantallaAudio::mostrarOpciones(){
    QString rutaMusica = ":/ui/btn_music_off_00.png";
    if(opciones.musica){
        rutaMusica = ":/ui/btn_music_on_00.png";
    }
    botonMusica->setIcon(QIcon(cargarSprite(rutaMusica, 1.5)));

    QString rutaEfectos = ":/ui/btn_sound_off_00.png";
    if(opciones.efectos){
        rutaEfectos = ":/ui/btn_sound_on_00.png";
    }
    botonEfectos->setIcon(QIcon(cargarSprite(rutaEfectos, 1.5)));

    // volume_bar_00.png no tiene rayitas encendidas y volume_bar_05.png las tiene todas
    QString rutaBarraMusica = ":/ui/volume_bar_0" + QString::number(opciones.volumenMusica) + ".png";
    barraMusica->setPixmap(cargarSprite(rutaBarraMusica, 2));
    QString rutaBarraEfectos = ":/ui/volume_bar_0" + QString::number(opciones.volumenEfectos) + ".png";
    barraEfectos->setPixmap(cargarSprite(rutaBarraEfectos, 2));
}

// MUSIC ON/OFF: alternarMusica() tambien pausa o sigue la musica que esta sonando
void PantallaAudio::cambiarMusica(){
    opciones.musica = sonidos.alternarMusica();
    archivos.guardarOpciones(opciones);
    mostrarOpciones();
}

// SOUND ON/OFF: al prenderlos suena una moneda para escucharlos
void PantallaAudio::cambiarEfectos(){
    opciones.efectos = sonidos.alternarEfectos();
    sonidos.reproducir(SONIDO_MONEDA);
    archivos.guardarOpciones(opciones);
    mostrarOpciones();
}

void PantallaAudio::bajarMusica(){
    if(opciones.volumenMusica > 0){
        opciones.volumenMusica = opciones.volumenMusica - 1;
    }
    sonidos.setVolumenMusica(opciones.volumenMusica);
    archivos.guardarOpciones(opciones);
    mostrarOpciones();
}

void PantallaAudio::subirMusica(){
    if(opciones.volumenMusica < volumenMaximo){
        opciones.volumenMusica = opciones.volumenMusica + 1;
    }
    sonidos.setVolumenMusica(opciones.volumenMusica);
    archivos.guardarOpciones(opciones);
    mostrarOpciones();
}

// Al cambiar el volumen de los efectos suena una moneda con el volumen nuevo
void PantallaAudio::bajarEfectos(){
    if(opciones.volumenEfectos > 0){
        opciones.volumenEfectos = opciones.volumenEfectos - 1;
    }
    sonidos.setVolumenEfectos(opciones.volumenEfectos);
    sonidos.reproducir(SONIDO_MONEDA);
    archivos.guardarOpciones(opciones);
    mostrarOpciones();
}

void PantallaAudio::subirEfectos(){
    if(opciones.volumenEfectos < volumenMaximo){
        opciones.volumenEfectos = opciones.volumenEfectos + 1;
    }
    sonidos.setVolumenEfectos(opciones.volumenEfectos);
    sonidos.reproducir(SONIDO_MONEDA);
    archivos.guardarOpciones(opciones);
    mostrarOpciones();
}

// La musica de prueba se apaga al volver al menu
void PantallaAudio::irAlMenu(){
    sonidos.detenerMusica();
    emit volver();
}

void PantallaAudio::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}
