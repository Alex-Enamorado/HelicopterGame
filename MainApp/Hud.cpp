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

    // Panel SCORE del pack (sin agrandar) con el numero en su parte oscura
    QGraphicsPixmapItem *panelPuntaje = escena->addPixmap(cargarSprite(":/ui/hud_score_panel_00.png", 1));
    panelPuntaje->setPos(285, 14);
    panelPuntaje->setZValue(10);
    textoPuntaje = crearTexto(escena, 285 + 44, 14);
    textoPuntaje->setFont(QFont("Consolas", 13, QFont::Bold));
    textoPuntaje->setDefaultTextColor(QColor(255, 220, 90));
    textoPuntaje->setZValue(11);

    // Indicador del viento, debajo de la franja; solo se ve en los niveles con viento
    textoViento = crearTexto(escena, 16, 62);
    textoViento->setFont(QFont("Consolas", 13, QFont::Bold));
    textoViento->setDefaultTextColor(QColor(170, 225, 255));
    textoViento->hide();

    // Indicador de combustible: el marco vacio del pack y encima una barra que se achica
    indicadorCombustible = escena->addPixmap(cargarSprite(":/ui/hud_fuel_gauge_03.png"));
    indicadorCombustible->setPos(592, 14);
    indicadorCombustible->setZValue(10);
    // La parte de adentro del marco mide 146 x 8 pixeles (73 x 4 en la imagen original)
    barraCombustible = escena->addRect(0, 0, 146, 8, Qt::NoPen, QBrush(QColor(90, 200, 80)));
    barraCombustible->setPos(592 + 38, 14 + 12);
    barraCombustible->setZValue(11);
    indicadorCombustible->hide();
    barraCombustible->hide();

    // Panel debajo de la franja, a la derecha, con las balas que quedan y las monedas
    QGraphicsRectItem *panelRecursos = escena->addRect(800, 62, 212, 38, QPen(QColor(240, 192, 48), 3),
                                                        QBrush(QColor(16, 24, 56, 210)));
    panelRecursos->setZValue(10);
    QGraphicsPixmapItem *iconoMunicion = escena->addPixmap(cargarSprite(":/recolectables/ammo_glint_00.png", 1));
    iconoMunicion->setPos(806, 65);
    iconoMunicion->setZValue(11);
    textoMunicion = crearTexto(escena, 840, 62);
    textoMunicion->setZValue(11);
    QGraphicsPixmapItem *iconoMoneda = escena->addPixmap(cargarSprite(":/ui/hud_coin_00.png"));
    iconoMoneda->setPos(906, 65);
    iconoMoneda->setZValue(11);
    textoMonedas = crearTexto(escena, 940, 62);
    textoMonedas->setDefaultTextColor(QColor(255, 220, 90));
    textoMonedas->setZValue(11);

    // Aviso grande debajo de la franja (misiles, sin combustible...)
    textoAlerta = crearTexto(escena, 212, 66);
    textoAlerta->setFont(QFont("Consolas", 20, QFont::Bold));
    textoAlerta->setDefaultTextColor(QColor(255, 200, 60));
    textoAlerta->setTextWidth(600);
    textoAlerta->document()->setDefaultTextOption(QTextOption(Qt::AlignHCenter));
    textoAlerta->setZValue(12);
    textoAlerta->hide();

    // Panel del mensaje de fin de mision, escondido al inicio
    panelMensaje = escena->addRect(212, 80, 600, 480, QPen(QColor(240, 192, 48), 6), QBrush(QColor(16, 24, 56, 230)));
    panelMensaje->setZValue(20);
    bannerMensaje = escena->addPixmap(QPixmap());
    bannerMensaje->setZValue(21);
    textoMensaje = crearTexto(escena, 232, 185);
    textoMensaje->setFont(QFont("Consolas", 13, QFont::Bold));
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

void Hud::actualizar(int vidas, int rescatados, int metaRescatados, double segundosRestantes, int numeroNivel, int puntaje){
    for(int i = 0; i < vidasMaximas; i++){
        if(i < vidas){
            corazones[i]->setPixmap(corazonLleno);
        } else {
            corazones[i]->setPixmap(corazonVacio);
        }
    }

    textoRescatados->setPlainText(QString::number(rescatados) + "/" + QString::number(metaRescatados));
    textoNivel->setPlainText("NIVEL " + QString::number(numeroNivel));
    textoPuntaje->setPlainText(QString::number(puntaje));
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
    bannerMensaje->setPos(512 - imagenBanner.width() / 2, 95);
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

// La barra cambia de largo y de color: verde, amarilla y roja
void Hud::mostrarCombustible(bool visible, double porcentaje){
    if(!visible){
        indicadorCombustible->hide();
        barraCombustible->hide();
        return;
    }
    if(porcentaje < 0){
        porcentaje = 0;
    }
    barraCombustible->setRect(0, 0, 146 * porcentaje / 100.0, 8);
    if(porcentaje > 50){
        barraCombustible->setBrush(QColor(90, 200, 80));
    } else if(porcentaje > 25){
        barraCombustible->setBrush(QColor(240, 192, 48));
    } else {
        barraCombustible->setBrush(QColor(230, 60, 50));
    }
    indicadorCombustible->show();
    barraCombustible->show();
}

// Sin balas el numero se pinta de rojo
void Hud::mostrarMunicion(int balas){
    textoMunicion->setPlainText(QString::number(balas));
    if(balas == 0){
        textoMunicion->setDefaultTextColor(QColor(255, 80, 80));
    } else {
        textoMunicion->setDefaultTextColor(Qt::white);
    }
}

void Hud::mostrarMonedas(int monedas){
    textoMonedas->setPlainText(QString::number(monedas));
}

void Hud::mostrarAlerta(const QString &texto, double segundos){
    textoAlerta->setPlainText(texto);
    textoAlerta->show();
    tiempoAlerta = segundos;
}

// El aviso se esconde solo cuando se acaba su tiempo
void Hud::actualizarAlerta(double segundosTranscurridos){
    if(tiempoAlerta <= 0){
        return;
    }
    tiempoAlerta -= segundosTranscurridos;
    if(tiempoAlerta <= 0){
        textoAlerta->hide();
    }
}

void Hud::ocultarAlerta(){
    tiempoAlerta = 0;
    textoAlerta->hide();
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
