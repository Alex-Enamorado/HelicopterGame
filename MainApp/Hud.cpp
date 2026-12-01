#include "Hud.h"
#include "Sprites.h"
#include <QFont>
#include <QPen>
#include <QBrush>
#include <QTextOption>
#include <QTextDocument>

using namespace std;

Hud::Hud(QGraphicsScene *escena){
    corazonLleno = cargarSprite(":/ui/hud_heart_00.png");
    corazonVacio = cargarSprite(":/ui/hud_heart_02.png");
    for(int i = 0; i < vidasMaximas; i++){
        corazones[i] = escena->addPixmap(corazonLleno);
        corazones[i]->setPos(16 + i * 40, 14);
        corazones[i]->setZValue(10);
    }

    QGraphicsPixmapItem *iconoCivil = escena->addPixmap(cargarSprite(":/ui/hud_survivor_00.png"));
    iconoCivil->setPos(170, 14);
    iconoCivil->setZValue(10);

    textoRescatados = crearTexto(escena, 210, 13);
    textoNivel = crearTexto(escena, 450, 13);
    textoTiempo = crearTexto(escena, 800, 13);

    // Indicador del viento, debajo de la franja; solo se ve en los niveles con viento
    textoViento = crearTexto(escena, 16, 62);
    textoViento->setFont(QFont("Consolas", 13, QFont::Bold));
    textoViento->setDefaultTextColor(QColor(170, 225, 255));
    textoViento->hide();

    // Panel del mensaje de fin de mision, escondido al inicio
    panelMensaje = escena->addRect(212, 100, 600, 420, QPen(QColor(240, 192, 48), 6), QBrush(QColor(16, 24, 56, 230)));
    panelMensaje->setZValue(20);
    bannerMensaje = escena->addPixmap(QPixmap());
    bannerMensaje->setZValue(21);
    textoMensaje = crearTexto(escena, 232, 210);
    textoMensaje->setFont(QFont("Consolas", 14, QFont::Bold));
    textoMensaje->setTextWidth(560);
    textoMensaje->document()->setDefaultTextOption(QTextOption(Qt::AlignHCenter));
    textoMensaje->setZValue(21);
    ocultarMensaje();

    // Cartel con el numero y nombre del nivel, se muestra unos segundos al empezar
    bannerNivel = escena->addPixmap(QPixmap());
    bannerNivel->setZValue(15);
    textoNombreNivel = crearTexto(escena, 212, 215);
    textoNombreNivel->setTextWidth(600);
    textoNombreNivel->document()->setDefaultTextOption(QTextOption(Qt::AlignHCenter));
    textoNombreNivel->setZValue(15);
    ocultarNivel();
}

void Hud::actualizar(int vidas, int rescatados, int metaRescatados, double segundosRestantes, int numeroNivel){
    for(int i = 0; i < vidasMaximas; i++){
        if(i < vidas){
            corazones[i]->setPixmap(corazonLleno);
        } else {
            corazones[i]->setPixmap(corazonVacio);
        }
    }

    textoRescatados->setPlainText(QString::number(rescatados) + "/" + QString::number(metaRescatados));
    textoNivel->setPlainText("NIVEL " + QString::number(numeroNivel));
    textoTiempo->setPlainText("TIEMPO " + formatearTiempo(segundosRestantes));

    // En los ultimos 20 segundos el tiempo se pinta de rojo
    if(segundosRestantes < 20){
        textoTiempo->setDefaultTextColor(QColor(255, 80, 80));
    } else {
        textoTiempo->setDefaultTextColor(Qt::white);
    }
}

void Hud::mostrarMensaje(const QString &rutaBanner, const QString &texto){
    QPixmap imagenBanner = cargarSprite(rutaBanner);
    bannerMensaje->setPixmap(imagenBanner);
    bannerMensaje->setPos(512 - imagenBanner.width() / 2, 115);
    textoMensaje->setPlainText(texto);

    panelMensaje->show();
    bannerMensaje->show();
    textoMensaje->show();
}

void Hud::ocultarMensaje(){
    panelMensaje->hide();
    bannerMensaje->hide();
    textoMensaje->hide();
}

void Hud::mostrarNivel(const QString &rutaBanner, const QString &nombreNivel){
    QPixmap imagenBanner = cargarSprite(rutaBanner);
    bannerNivel->setPixmap(imagenBanner);
    bannerNivel->setPos(512 - imagenBanner.width() / 2, 120);
    textoNombreNivel->setPlainText(nombreNivel);
    bannerNivel->show();
    textoNombreNivel->show();
}

void Hud::ocultarNivel(){
    bannerNivel->hide();
    textoNombreNivel->hide();
}

// Flechas segun la direccion y la fuerza del viento; en calma no se muestra nada
void Hud::mostrarViento(double vientoX, double vientoY){
    QString flechas = "";
    if(vientoX > 10 || vientoX < -10){
        double fuerza = vientoX;
        if(fuerza < 0){
            fuerza = -fuerza;
        }
        int cantidad = 1 + (int)(fuerza / 50);
        if(cantidad > 3){
            cantidad = 3;
        }
        QString flecha = ">";
        if(vientoX < 0){
            flecha = "<";
        }
        flechas += flecha.repeated(cantidad);
    }
    if(vientoY > 80){
        flechas += " v";
    } else if(vientoY < -80){
        flechas += " ^";
    }

    if(flechas.isEmpty()){
        textoViento->hide();
        return;
    }
    textoViento->setPlainText("VIENTO " + flechas);
    textoViento->show();
}

QGraphicsTextItem *Hud::crearTexto(QGraphicsScene *escena, double x, double y){
    QGraphicsTextItem *texto = escena->addText("");
    texto->setFont(QFont("Consolas", 18, QFont::Bold));
    texto->setDefaultTextColor(Qt::white);
    texto->setPos(x, y);
    texto->setZValue(10);
    return texto;
}

// Convierte los segundos a formato mm:ss
QString Hud::formatearTiempo(double segundos){
    int totalSegundos = (int)segundos;
    int minutos = totalSegundos / 60;
    int segundosSobrantes = totalSegundos % 60;

    QString textoMinutos = QString::number(minutos);
    if(minutos < 10){
        textoMinutos = "0" + textoMinutos;
    }
    QString textoSegundos = QString::number(segundosSobrantes);
    if(segundosSobrantes < 10){
        textoSegundos = "0" + textoSegundos;
    }
    return textoMinutos + ":" + textoSegundos;
}
