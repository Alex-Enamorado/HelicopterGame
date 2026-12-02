#include "PantallaRecords.h"
#include "Sprites.h"
#include "Constantes.h"
#include "Hud.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>

using namespace std;

namespace{
    // Mismo estilo de panel que la pantalla de instrucciones
    const char *estiloPanel =
        "color:#ffffff;"
        "font-family:Consolas;"
        "font-size:17px;"
        "background-color:rgba(16, 24, 56, 240);"
        "border:4px solid #f0c030;"
        "padding:12px;";
}

PantallaRecords::PantallaRecords(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    QLabel *titulo = new QLabel("RECORDS", this);
    titulo->setStyleSheet("color:#f0c030; font-family:Consolas; font-size:40px; font-weight:bold; background:transparent;");

    tablaRecords = new QLabel(this);
    tablaRecords->setStyleSheet(estiloPanel);
    tablaRecords->setFixedSize(470, 330);
    tablaRecords->setAlignment(Qt::AlignTop | Qt::AlignLeft);

    textoTiempos = new QLabel(this);
    textoTiempos->setStyleSheet(estiloPanel);
    textoTiempos->setFixedWidth(400);

    // Buscador: busqueda lineal del mejor record de un piloto
    campoBuscar = new QLineEdit(this);
    campoBuscar->setMaxLength(12);
    campoBuscar->setFixedSize(220, 38);
    campoBuscar->setPlaceholderText("Nombre del piloto");
    campoBuscar->setStyleSheet("background-color:#101838; border:3px solid #f0c030; color:#ffffff;"
                               "font-family:Consolas; font-size:18px; padding-left:6px;");
    QPushButton *botonBuscar = new QPushButton("BUSCAR", this);
    botonBuscar->setFixedSize(130, 38);
    botonBuscar->setCursor(Qt::PointingHandCursor);
    botonBuscar->setStyleSheet("QPushButton{background-color:#1e3270; border:3px solid #f0c030; color:#ffffff;"
                               "font-family:Consolas; font-size:17px; font-weight:bold;}");
    connect(botonBuscar, &QPushButton::clicked, this, &PantallaRecords::buscar);
    connect(campoBuscar, &QLineEdit::returnPressed, this, &PantallaRecords::buscar);

    resultadoBusqueda = new QLabel(this);
    resultadoBusqueda->setStyleSheet(estiloPanel);
    resultadoBusqueda->setFixedWidth(400);
    resultadoBusqueda->setWordWrap(true);
    resultadoBusqueda->hide();

    QPushButton *botonVolver = crearBotonConImagen(":/ui/btn_main_menu_00.png", this, 1.5);
    connect(botonVolver, &QPushButton::clicked, this, &PantallaRecords::volver);

    QHBoxLayout *filaBuscar = new QHBoxLayout();
    filaBuscar->addWidget(campoBuscar);
    filaBuscar->addWidget(botonBuscar);
    filaBuscar->addStretch(1);

    QVBoxLayout *columnaDerecha = new QVBoxLayout();
    columnaDerecha->setSpacing(12);
    columnaDerecha->addWidget(textoTiempos);
    columnaDerecha->addLayout(filaBuscar);
    columnaDerecha->addWidget(resultadoBusqueda);
    columnaDerecha->addStretch(1);

    QHBoxLayout *filaCentral = new QHBoxLayout();
    filaCentral->setSpacing(20);
    filaCentral->addStretch(1);
    filaCentral->addWidget(tablaRecords);
    filaCentral->addLayout(columnaDerecha);
    filaCentral->addStretch(1);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setSpacing(14);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(titulo, 0, Qt::AlignHCenter);
    disposicionVertical->addLayout(filaCentral);
    disposicionVertical->addWidget(botonVolver, 0, Qt::AlignHCenter);
    disposicionVertical->addStretch(1);

    actualizar();
}

// Lee records.txt y tiempos.txt cada vez que se abre la pantalla
void PantallaRecords::actualizar(){
    Record lista[maximoRecords];
    int cantidad = archivos.leerRecords(lista, maximoRecords);
    // Por si alguien edito el archivo a mano, se vuelve a ordenar
    GestorArchivos::ordenarRecords(lista, cantidad);

    QString tabla = " #  PILOTO        PUNTOS  NIVEL\n";
    if(cantidad == 0){
        tabla += "\n Todavia no hay records.\n Juega una partida!";
    }
    for(int i = 0; i < cantidad; i++){
        // arg con ancho fijo arma las columnas; ancho negativo alinea a la izquierda
        tabla += QString("%1  %2 %3  %4\n").arg(i + 1, 2).arg(lista[i].nombre, -12)
                 .arg(lista[i].puntaje, 7).arg(lista[i].nivel, 5);
    }
    tablaRecords->setText(tabla);

    QString tiempos = "MEJORES TIEMPOS";
    for(int numero = 1; numero <= cantidadNiveles; numero++){
        QString nombre;
        double segundos = 0;
        tiempos += "\nNivel " + QString::number(numero) + ":  ";
        if(archivos.leerMejorTiempo(numero, nombre, segundos)){
            tiempos += Hud::formatearTiempo(segundos) + "  " + nombre;
        } else {
            tiempos += "--:--";
        }
    }
    textoTiempos->setText(tiempos);
    resultadoBusqueda->hide();
}

// Busca el mejor record del nombre escrito (busqueda lineal en la tabla ordenada)
void PantallaRecords::buscar(){
    QString nombre = campoBuscar->text().trimmed();
    if(nombre.isEmpty()){
        resultadoBusqueda->setText("Escribe un nombre para buscar.");
        resultadoBusqueda->show();
        return;
    }

    Record lista[maximoRecords];
    int cantidad = archivos.leerRecords(lista, maximoRecords);
    GestorArchivos::ordenarRecords(lista, cantidad);
    int posicion = GestorArchivos::buscarRecord(lista, cantidad, nombre);
    if(posicion == -1){
        resultadoBusqueda->setText("No hay records de " + nombre + ".");
    } else {
        resultadoBusqueda->setText(lista[posicion].nombre + ": " + QString::number(lista[posicion].puntaje)
                                   + " puntos\nPuesto " + QString::number(posicion + 1)
                                   + ", llego al nivel " + QString::number(lista[posicion].nivel));
    }
    resultadoBusqueda->show();
}

void PantallaRecords::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}
