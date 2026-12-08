#include "Obstaculo.h"
#include "Constantes.h"
#include <QRandomGenerator>

using namespace std;

const double velocidadDron = 120;
const double avisoRafaga = 0.7;   // segundos que la rafaga solo avisa antes de explotar

// El tema es el numero de nivel: cada escenario tiene su propio obstaculo alto y bajo
Obstaculo::Obstaculo(TipoObstaculo tipoDeObstaculo, double posicionX, int tema)
    : tipo(tipoDeObstaculo){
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
        // Dos frames: el aviso y la explosion, cada uno dura avisoRafaga; no se repite
        animacion.cargar(":/obstaculos/flak_burst", 2, avisoRafaga, false);
        setOpacity(0.55);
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
    setPixmap(animacion.frameActual());

    // Los estaticos van apoyados en el suelo; los que vuelan aparecen a una altura al azar
    if(tipo == DRON){
        limiteArriba = altoHud + 10;
        limiteAbajo = alturaSuelo - pixmap().height() - 40;
        int alturaInicial = QRandomGenerator::global()->bounded(altoHud + 10, 340);
        setPos(posicionX, alturaInicial);
    } else if(tipo == HELI_ENEMIGO){
        // El helicoptero enemigo se mece poco: 30 pixeles arriba y abajo de su altura
        int alturaBase = QRandomGenerator::global()->bounded(110, 300);
        limiteArriba = alturaBase - 30;
        limiteAbajo = alturaBase + 30;
        setPos(posicionX, alturaBase);
    } else {
        setPos(posicionX, alturaSuelo - pixmap().height());
    }
}

void Obstaculo::actualizar(double segundosTranscurridos, double avance){
    // Todo el mundo se corre a la izquierda lo que avanzo el helicoptero
    double nuevaX = x() - avance + velocidadX * segundosTranscurridos;
    setX(nuevaX);

    if(tipo == TORRE || tipo == CASA){
        return;
    }

    // La rafaga no se mueve sola: primero avisa transparente y luego explota
    if(tipo == RAFAGA){
        tiempoVida += segundosTranscurridos;
        if(esPeligroso()){
            setOpacity(1.0);
        }
        animacion.actualizar(segundosTranscurridos);
        setPixmap(animacion.frameActual());
        return;
    }

    // Los que vuelan suben y bajan rebotando entre sus dos limites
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
}

bool Obstaculo::salioDePantalla() const{
    return x() + pixmap().width() < 0;
}

// La artilleria marca el punto donde va a explotar con su centro
void Obstaculo::colocarCentro(double centroX, double centroY){
    // setPos recibe la esquina de arriba a la izquierda: se resta la mitad del tamano para centrarla
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
}

// Solo la rafaga termina sola, cuando ya se vio su explosion
bool Obstaculo::termino() const{
    return tipo == RAFAGA && animacion.termino();
}

// Durante el aviso la rafaga todavia no hace dano
bool Obstaculo::esPeligroso() const{
    if(tipo == RAFAGA){
        return tiempoVida >= avisoRafaga;
    }
    return true;
}

// Las balas atraviesan la explosion de la artilleria
bool Obstaculo::detieneBalas() const{
    return tipo != RAFAGA;
}

bool Obstaculo::esDestructible() const{
    return tipo == DRON || tipo == HELI_ENEMIGO;
}

bool Obstaculo::puedeDisparar() const{
    return tipo == DRON || tipo == HELI_ENEMIGO;
}

// Cuenta el tiempo hasta el siguiente disparo; el helicoptero enemigo dispara mas seguido
bool Obstaculo::listoParaDisparar(double segundosTranscurridos, double intervalo){
    tiempoParaDisparar -= segundosTranscurridos;
    if(tiempoParaDisparar > 0){
        return false;
    }
    // generateDouble da un numero al azar entre 0 y 1, asi la variacion queda entre 0.8 y 1.2
    double azar = QRandomGenerator::global()->generateDouble();
    double variacion = 0.8 + azar * 0.4;
    tiempoParaDisparar = intervalo * variacion;
    if(tipo == HELI_ENEMIGO){
        tiempoParaDisparar = tiempoParaDisparar * 0.6;
    }
    return true;
}

// Solo se marca; Juego hace la explosion y lo libera en procesarDerribos()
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

// Puntos que gana el jugador si lo derriba con una bala
int Obstaculo::getPuntos() const{
    if(tipo == HELI_ENEMIGO){
        return 150;
    }
    if(tipo == DRON){
        return 50;
    }
    return 0;
}

// Monedas que suelta al ser derribado por el jugador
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
