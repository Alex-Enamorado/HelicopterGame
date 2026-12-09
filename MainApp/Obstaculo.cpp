#include "Obstaculo.h"
#include "Constantes.h"
#include "Sprites.h"
#include <QRandomGenerator>
#include <QTransform>

using namespace std;

const double velocidadDron = 120;
const double subidaGranada = 0.7;      // subida granada
const double duracionFrameRafaga = 0.3;   // duracion frame

// segun el nivel
Obstaculo::Obstaculo(TipoObstaculo tipoDeObstaculo, double posicionX, int tema){
    tipo = tipoDeObstaculo;
    if(tipo == TORRE){
        if(tema == 2){
            animacion.cargar(":/obstaculos/prop_palm", 1, 1.0);
        } else if(tema == 3){
            animacion.cargar(":/obstaculos/prop_pine", 1, 1.0);
        } else {
            animacion.cargar(":/obstaculos/control_tower", 1, 1.0);
        }
    } else if(tipo == CASA){
        if(tema == 2){
            animacion.cargar(":/obstaculos/hangar", 1, 1.0);
        } else if(tema == 3){
            animacion.cargar(":/obstaculos/enemy_bunker", 1, 1.0);
        } else {
            animacion.cargar(":/obstaculos/ruined_house", 1, 1.0);
        }
    } else if(tipo == RAFAGA){
        // explosion
        animacion.cargar(":/obstaculos/flak_burst", 3, duracionFrameRafaga, false);
        // granada
        QTransform giro;
        giro.rotate(-90);
        imagenGranada = cargarSprite(":/proyectiles/bullet_00.png", 3).transformed(giro);
    } else if(tipo == DRON){
        animacion.cargar(":/obstaculos/drone_hover", 2, 0.1);
        velocidadX = -60;
        rapidezVertical = velocidadDron;
    } else {
        animacion.cargar(":/obstaculos/enemy_heli_fly", 4, 0.06);
        velocidadX = -110;
        rapidezVertical = 40;
    }
    velocidadY = rapidezVertical;
    // imagen inicial
    if(tipo == RAFAGA){
        setPixmap(imagenGranada);
        contorno = crearItemContorno(this);
        contorno->setPixmap(crearContorno(imagenGranada));
    } else {
        setPixmap(animacion.frameActual());
        animacion.prepararContornos();
        contorno = crearItemContorno(this);
        contorno->setPixmap(animacion.contornoActual());
    }

    // altura
    if(tipo == DRON){
        limiteArriba = altoHud + 10;
        limiteAbajo = alturaSuelo - pixmap().height() - 40;
        int alturaInicial = QRandomGenerator::global()->bounded(altoHud + 10, 340);
        setPos(posicionX, alturaInicial);
    } else if(tipo == HELI_ENEMIGO){
        // heli enemigo
        int alturaBase = QRandomGenerator::global()->bounded(110, 300);
        limiteArriba = alturaBase - 30;
        limiteAbajo = alturaBase + 30;
        setPos(posicionX, alturaBase);
    } else {
        setPos(posicionX, alturaSuelo - pixmap().height());
    }
}

void Obstaculo::actualizar(double segundosTranscurridos, double avance){
    // mover
    double nuevaX = x() - avance + velocidadX * segundosTranscurridos;
    setX(nuevaX);

    // estaticos
    if(tipo == TORRE){
        return;
    }
    if(tipo == CASA){
        return;
    }

    if(tipo == RAFAGA){
        actualizarRafaga(segundosTranscurridos);
        return;
    }

    // rebotar
    setY(y() + velocidadY * segundosTranscurridos);
    if(y() < limiteArriba){
        setY(limiteArriba);
        velocidadY = rapidezVertical;
    }
    if(y() > limiteAbajo){
        setY(limiteAbajo);
        velocidadY = -rapidezVertical;
    }

    animacion.actualizar(segundosTranscurridos);
    setPixmap(animacion.frameActual());
    contorno->setPixmap(animacion.contornoActual());
}

bool Obstaculo::salioDePantalla() const{
    return x() + pixmap().width() < 0;
}

// apuntar granada
void Obstaculo::apuntar(double centroX, double centroY){
    objetivoY = centroY;
    double esquinaX = centroX - pixmap().width() / 2.0;
    setPos(esquinaX, alturaSuelo);
    double centroInicialY = alturaSuelo + pixmap().height() / 2.0;
    double distancia = centroInicialY - objetivoY;
    velocidadY = -distancia / subidaGranada;   // sube
}

// subir granada
void Obstaculo::actualizarRafaga(double segundosTranscurridos){
    if(exploto){
        tiempoExplosion += segundosTranscurridos;
        animacion.actualizar(segundosTranscurridos);
        setPixmap(animacion.frameActual());
        return;
    }

    setY(y() + velocidadY * segundosTranscurridos);
    double centroY = y() + pixmap().height() / 2.0;
    if(centroY > objetivoY){
        return;   // todavia no
    }
    // ya llego
    setY(objetivoY - pixmap().height() / 2.0);
    explotar();
}

// explotar
void Obstaculo::explotar(){
    double centroX = x() + pixmap().width() / 2.0;
    double centroY = y() + pixmap().height() / 2.0;
    exploto = true;
    setPixmap(animacion.frameActual());
    colocarCentro(centroX, centroY);
    contorno->hide();
}

// centrar
void Obstaculo::colocarCentro(double centroX, double centroY){
    // centrar
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
}

// ya termino
bool Obstaculo::termino() const{
    if(tipo != RAFAGA){
        return false;
    }
    return animacion.termino();
}

// es granada
bool Obstaculo::esGranada() const{
    if(tipo != RAFAGA){
        return false;
    }
    if(exploto){
        return false;
    }
    return true;
}

// hace dano
bool Obstaculo::esPeligroso() const{
    if(tipo == RAFAGA){
        if(!exploto){
            return true;
        }
        double finExplosion = 2 * duracionFrameRafaga;
        return tiempoExplosion < finExplosion;
    }
    return true;
}

// deja pasar balas
bool Obstaculo::detieneBalas() const{
    if(tipo == RAFAGA){
        return false;
    }
    return true;
}

bool Obstaculo::esDestructible() const{
    if(tipo == DRON){
        return true;
    }
    if(tipo == HELI_ENEMIGO){
        return true;
    }
    return false;
}

bool Obstaculo::puedeDisparar() const{
    if(tipo == DRON){
        return true;
    }
    if(tipo == HELI_ENEMIGO){
        return true;
    }
    return false;
}

// listo para disparar
bool Obstaculo::listoParaDisparar(double segundosTranscurridos, double intervalo){
    tiempoParaDisparar -= segundosTranscurridos;
    if(tiempoParaDisparar > 0){
        return false;
    }
    // random
    double azar = QRandomGenerator::global()->generateDouble();
    double variacion = 0.8 + azar * 0.4;
    tiempoParaDisparar = intervalo * variacion;
    if(tipo == HELI_ENEMIGO){
        tiempoParaDisparar = tiempoParaDisparar * 0.6;
    }
    return true;
}

// derribar
void Obstaculo::derribar(bool porJugador){
    derribado = true;
    derribadoPorJugador = porJugador;
}

bool Obstaculo::estaDerribado() const{
    return derribado;
}

bool Obstaculo::fueDerribadoPorJugador() const{
    return derribadoPorJugador;
}

// puntos
int Obstaculo::getPuntos() const{
    if(tipo == HELI_ENEMIGO){
        return 150;
    }
    if(tipo == DRON){
        return 50;
    }
    return 0;
}

// monedas
int Obstaculo::getMonedas() const{
    if(tipo == HELI_ENEMIGO){
        return 3;
    }
    if(tipo == DRON){
        return 2;
    }
    return 0;
}

QString Obstaculo::descripcionChoque() const{
    if(tipo == RAFAGA){
        return "Impacto de artilleria";
    }
    return "Choque con un obstaculo";
}

QString Obstaculo::descripcionDerribo() const{
    if(tipo == HELI_ENEMIGO){
        return "Helicoptero enemigo derribado";
    }
    return "Dron destruido";
}
