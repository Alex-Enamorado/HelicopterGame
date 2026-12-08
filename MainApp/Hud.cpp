#include "Hud.h"
#include "Sprites.h"
#include <QFont>
#include <QPen>
#include <QBrush>
#include <QTextOption>
#include <QTextDocument>

using namespace std;

// Crea todas las partes del HUD; la escena es la duena de todos estos items
Hud::Hud(QGraphicsScene *escena){
    crearFranjaSuperior(escena);
    crearPanelViento(escena);
    crearIndicadorCombustible(escena);
    crearPanelBalasYMonedas(escena);
    crearPanelEscudo(escena);
    crearAvisosYMensajes(escena);
}

// Franja de arriba: corazones, civiles rescatados, puntaje, nivel y tiempo
void Hud::crearFranjaSuperior(QGraphicsScene *escena){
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
}

// Panel WIND del pack debajo de la franja: el anemometro va en el hueco (67, 6) y las barras en (13, 27).
// La rosa de los vientos mide 48 x 48 y no cabe en el panel, por eso va a su derecha
void Hud::crearPanelViento(QGraphicsScene *escena){
    QGraphicsPixmapItem *panelViento = escena->addPixmap(cargarSprite(":/viento/hud_wind_panel_00.png", 1));
    panelViento->setPos(10, 63);
    panelViento->setZValue(10);
    for(int i = 0; i < 4; i++){
        imagenesFuerzaViento[i] = cargarSprite(":/viento/hud_wind_strength_0" + QString::number(i) + ".png", 1);
    }
    barrasViento = escena->addPixmap(imagenesFuerzaViento[0]);
    barrasViento->setPos(10 + 13, 63 + 27);
    barrasViento->setZValue(11);

    animacionAnemometro.cargar(":/viento/anemometer_spin", 4, 0.15, true, false, 1);
    anemometro = escena->addPixmap(animacionAnemometro.frameActual());
    anemometro->setPos(10 + 67, 63 + 6);
    anemometro->setZValue(11);

    // Sin viento se ve la rosa sin aguja
    rosaSinAguja = cargarSprite(":/viento/compass_rose_base_00.png", 1);
    rosaVientos = escena->addPixmap(rosaSinAguja);
    rosaVientos->setPos(10 + 108 + 6, 63 - 2);
    rosaVientos->setZValue(10);
}

// Indicador de combustible: el marco vacio del pack y encima una barra que se achica
void Hud::crearIndicadorCombustible(QGraphicsScene *escena){
    indicadorCombustible = escena->addPixmap(cargarSprite(":/ui/hud_fuel_gauge_03.png"));
    indicadorCombustible->setPos(592, 14);
    indicadorCombustible->setZValue(10);
    // La parte de adentro del marco mide 146 x 8 pixeles (73 x 4 en la imagen original)
    barraCombustible = escena->addRect(0, 0, 146, 8, Qt::NoPen, QBrush(QColor(90, 200, 80)));
    barraCombustible->setPos(592 + 38, 14 + 12);
    barraCombustible->setZValue(11);
    indicadorCombustible->hide();
    barraCombustible->hide();
}

// Panel debajo de la franja, a la derecha, con las balas que quedan y las monedas
void Hud::crearPanelBalasYMonedas(QGraphicsScene *escena){
    QPen bordeDorado(QColor(240, 192, 48), 3);
    QBrush fondoAzul(QColor(16, 24, 56, 210));
    QGraphicsRectItem *panelRecursos = escena->addRect(816, 62, 196, 38, bordeDorado, fondoAzul);
    panelRecursos->setZValue(10);
    QGraphicsPixmapItem *iconoMunicion = escena->addPixmap(cargarSprite(":/recolectables/ammo_glint_00.png", 1));
    iconoMunicion->setPos(822, 65);
    iconoMunicion->setZValue(11);
    textoMunicion = crearTexto(escena, 856, 62);
    textoMunicion->setZValue(11);
    QGraphicsPixmapItem *iconoMoneda = escena->addPixmap(cargarSprite(":/ui/hud_coin_00.png"));
    iconoMoneda->setPos(914, 65);
    iconoMoneda->setZValue(11);
    textoMonedas = crearTexto(escena, 948, 62);
    textoMonedas->setDefaultTextColor(QColor(255, 220, 90));
    textoMonedas->setZValue(11);
}

// Debajo del panel de balas: si el escudo esta listo, encendido o recargando.
// Solo se ve si el jugador ya compro el escudo
void Hud::crearPanelEscudo(QGraphicsScene *escena){
    QPen bordeDorado(QColor(240, 192, 48), 3);
    QBrush fondoAzul(QColor(16, 24, 56, 210));
    panelEscudo = escena->addRect(816, 104, 196, 30, bordeDorado, fondoAzul);
    panelEscudo->setZValue(10);
    textoEscudo = crearTexto(escena, 822, 104);
    textoEscudo->setFont(QFont("Consolas", 13, QFont::Bold));
    textoEscudo->setZValue(11);
    panelEscudo->hide();
    textoEscudo->hide();
}

// Aviso grande, panel de fin de mision y cartel del nivel (todos empiezan escondidos)
void Hud::crearAvisosYMensajes(QGraphicsScene *escena){
    // Aviso grande debajo de la franja (misiles, sin combustible...)
    textoAlerta = crearTexto(escena, 212, 66);
    textoAlerta->setFont(QFont("Consolas", 20, QFont::Bold));
    textoAlerta->setDefaultTextColor(QColor(255, 200, 60));
    textoAlerta->setTextWidth(600);
    centrarTexto(textoAlerta);
    textoAlerta->setZValue(12);
    textoAlerta->hide();

    // Panel del mensaje de fin de mision
    QPen bordeDorado(QColor(240, 192, 48), 6);
    QBrush fondoAzul(QColor(16, 24, 56, 230));
    panelMensaje = escena->addRect(212, 80, 600, 480, bordeDorado, fondoAzul);
    panelMensaje->setZValue(20);
    bannerMensaje = escena->addPixmap(QPixmap());
    bannerMensaje->setZValue(21);
    textoMensaje = crearTexto(escena, 232, 185);
    textoMensaje->setFont(QFont("Consolas", 13, QFont::Bold));
    textoMensaje->setTextWidth(560);
    centrarTexto(textoMensaje);
    textoMensaje->setZValue(21);
    ocultarMensaje();

    // Cartel con el numero y nombre del nivel, se muestra unos segundos al empezar
    bannerNivel = escena->addPixmap(QPixmap());
    bannerNivel->setZValue(15);
    textoNombreNivel = crearTexto(escena, 212, 215);
    textoNombreNivel->setTextWidth(600);
    centrarTexto(textoNombreNivel);
    textoNombreNivel->setZValue(15);
    ocultarNivel();
}

// Centra el texto dentro de su ancho (setTextWidth)
void Hud::centrarTexto(QGraphicsTextItem *texto){
    QTextOption opcionCentrado(Qt::AlignHCenter);
    texto->document()->setDefaultTextOption(opcionCentrado);
}

void Hud::setModoArcade(bool esArcade){
    modoArcade = esArcade;
    // "ETAPA 10" es mas largo que "NIVEL 1": en el arcade el texto se corre a la izquierda
    // para no tapar el indicador de combustible
    if(modoArcade){
        textoNivel->setPos(428, 13);
    } else {
        textoNivel->setPos(450, 13);
    }
}

// En los niveles: civiles / meta, NIVEL y el tiempo que queda.
// En el arcade: civiles rescatados, ETAPA (numeroNivel) y el tiempo jugado (cuenta hacia arriba)
void Hud::actualizar(int vidas, int rescatados, int metaRescatados, double segundos, int numeroNivel, int puntaje){
    for(int i = 0; i < vidasMaximas; i++){
        if(i < vidas){
            corazones[i]->setPixmap(corazonLleno);
        } else {
            corazones[i]->setPixmap(corazonVacio);
        }
    }

    textoPuntaje->setPlainText(QString::number(puntaje));
    textoTiempo->setPlainText("TIEMPO " + formatearTiempo(segundos));

    if(modoArcade){
        textoRescatados->setPlainText(QString::number(rescatados));
        textoNivel->setPlainText("ETAPA " + QString::number(numeroNivel));
        textoTiempo->setDefaultTextColor(Qt::white);
        return;
    }

    textoRescatados->setPlainText(QString::number(rescatados) + "/" + QString::number(metaRescatados));
    textoNivel->setPlainText("NIVEL " + QString::number(numeroNivel));
    // En los ultimos 20 segundos el tiempo se pinta de rojo
    if(segundos < 20){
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

// El cartel LEVEL con el nombre del nivel debajo; en el arcade no hay cartel, solo el texto
void Hud::mostrarNivel(const QString &rutaBanner, const QString &nombreNivel){
    textoNombreNivel->setPlainText(nombreNivel);
    textoNombreNivel->show();
    if(rutaBanner.isEmpty()){
        bannerNivel->hide();
        return;
    }
    QPixmap imagenBanner = cargarSprite(rutaBanner);
    bannerNivel->setPixmap(imagenBanner);
    bannerNivel->setPos(512 - imagenBanner.width() / 2, 120);
    bannerNivel->show();
}

void Hud::ocultarNivel(){
    bannerNivel->hide();
    textoNombreNivel->hide();
}

// Fuerza del viento de 0 (calma) a 3. vientoX es una corriente (px/s) y vientoY una aceleracion (px/s2),
// por eso cada uno se divide entre su propia medida
int Hud::fuerzaViento(double vientoX, double vientoY){
    // Se trabaja con el valor positivo (no importa hacia donde sople)
    double fuerzaX = vientoX;
    if(fuerzaX < 0){
        fuerzaX = -fuerzaX;
    }
    double fuerzaY = vientoY;
    if(fuerzaY < 0){
        fuerzaY = -fuerzaY;
    }
    // Calma: muy poco viento de lado y muy poco hacia arriba o abajo
    if(fuerzaX <= 10){
        if(fuerzaY <= 80){
            return 0;
        }
    }

    // Se usa la parte que empuja mas
    double mayor = fuerzaX / 40;
    if(fuerzaY / 150 > mayor){
        mayor = fuerzaY / 150;
    }
    int fuerza = 1 + (int)mayor;
    if(fuerza > 3){
        fuerza = 3;
    }
    return fuerza;
}

// Panel WIND: barras con la fuerza, el anemometro y la rosa con la aguja hacia donde empuja el viento
void Hud::mostrarViento(double vientoX, double vientoY, double segundosTranscurridos){
    int fuerza = fuerzaViento(vientoX, vientoY);
    barrasViento->setPixmap(imagenesFuerzaViento[fuerza]);

    // El anemometro gira mas rapido con mas fuerza: con fuerza 2 su tiempo corre el doble.
    // Con fuerza 0 el tiempo no avanza y se queda quieto
    animacionAnemometro.actualizar(segundosTranscurridos * fuerza);
    anemometro->setPixmap(animacionAnemometro.frameActual());

    if(fuerza == 0){
        rosaVientos->setPixmap(rosaSinAguja);
        direccionViento = "";
        return;
    }

    // La direccion se arma como en una brujula: n (arriba) o s (abajo) y despues e (derecha) o w (izquierda).
    // En Qt la y positiva es hacia abajo
    QString direccion = "";
    if(vientoY < -80){
        direccion = "n";
    } else if(vientoY > 80){
        direccion = "s";
    }
    if(vientoX > 10){
        direccion = direccion + "e";
    } else if(vientoX < -10){
        direccion = direccion + "w";
    }

    // Solo se cargan los frames cuando cambia la direccion; la aguja tiembla un poco (4 frames)
    if(direccion != direccionViento){
        direccionViento = direccion;
        animacionRosa.cargar(":/viento/compass_rose_" + direccion, 4, 0.12, true, false, 1);
    }
    animacionRosa.actualizar(segundosTranscurridos);
    rosaVientos->setPixmap(animacionRosa.frameActual());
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
    double anchoBarra = 146 * porcentaje / 100.0;
    barraCombustible->setRect(0, 0, anchoBarra, 8);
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

// Encendido: celeste con los segundos que le quedan. Recargando: gris con los segundos que faltan
void Hud::mostrarEscudo(bool visible, double tiempoActivo, double tiempoRecarga){
    if(!visible){
        panelEscudo->hide();
        textoEscudo->hide();
        return;
    }
    // Se redondea hacia arriba: con 4.2 segundos dice 5, asi no muestra 0 mientras sigue encendido
    int segundosActivo = (int)tiempoActivo;
    if(segundosActivo < tiempoActivo){
        segundosActivo++;
    }
    int segundosRecarga = (int)tiempoRecarga;
    if(segundosRecarga < tiempoRecarga){
        segundosRecarga++;
    }
    if(tiempoActivo > 0){
        textoEscudo->setPlainText("C ESCUDO: " + QString::number(segundosActivo) + " s");
        textoEscudo->setDefaultTextColor(QColor(110, 220, 255));
    } else if(tiempoRecarga > 0){
        textoEscudo->setPlainText("C RECARGA: " + QString::number(segundosRecarga) + " s");
        textoEscudo->setDefaultTextColor(QColor(150, 160, 180));
    } else {
        textoEscudo->setPlainText("C ESCUDO: LISTO");
        textoEscudo->setDefaultTextColor(QColor(110, 230, 110));
    }
    panelEscudo->show();
    textoEscudo->show();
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
