#include "Obstaculo.h"
#include "Constantes.h"
#include "Sprites.h"
#include <QRandomGenerator>
#include <QTransform>

using namespace std;

const double velocidadDron = 120;
const double subidaGranada = 0.7;      // segundos que tarda la granada en subir: el aviso para esquivarla
const double duracionFrameRafaga = 0.3;   // fogonazo, explosion y humo duran esto cada uno

// El tema es el numero de nivel: cada escenario tiene su propio obstaculo alto y bajo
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
        // La explosion tiene tres frames (fogonazo, explosion y humo) y no se repite
        animacion.cargar(":/obstaculos/flak_burst", 3, duracionFrameRafaga, false);
        // Mientras sube se ve la granada: la bala del pack, mas grande y girada para que apunte arriba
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
    // La rafaga empieza como granada; los demas con el primer frame de su animacion.
    // Todo lo que hace dano lleva un contorno rojo; la granada solo mientras sube (la explosion ya se ve sola)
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

    // La torre y la casa no hacen nada mas: estan quietas en el suelo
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
    contorno->setPixmap(animacion.contornoActual());
}

bool Obstaculo::salioDePantalla() const{
    return x() + pixmap().width() < 0;
}

// La artilleria dispara desde el suelo: la granada sale debajo del punto donde va a explotar
// y sube con la velocidad justa para llegar a esa altura en subidaGranada segundos
void Obstaculo::apuntar(double centroX, double centroY){
    objetivoY = centroY;
    double esquinaX = centroX - pixmap().width() / 2.0;
    setPos(esquinaX, alturaSuelo);
    double centroInicialY = alturaSuelo + pixmap().height() / 2.0;
    double distancia = centroInicialY - objetivoY;
    velocidadY = -distancia / subidaGranada;   // negativa porque sube
}

// La granada sube; al llegar a su altura explota en ese punto y se ve la explosion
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
        return;   // todavia no llega
    }
    // Llego: se pone justo en su altura y explota ahi
    setY(objetivoY - pixmap().height() / 2.0);
    explotar();
}

// La granada explota donde esta: al llegar a su altura o al chocar con el helicoptero.
// La explosion queda centrada donde estaba la granada y ya no se ve su contorno
void Obstaculo::explotar(){
    double centroX = x() + pixmap().width() / 2.0;
    double centroY = y() + pixmap().height() / 2.0;
    exploto = true;
    setPixmap(animacion.frameActual());
    colocarCentro(centroX, centroY);
    contorno->hide();
}

// Pone el centro del sprite en el punto dado
void Obstaculo::colocarCentro(double centroX, double centroY){
    // setPos recibe la esquina de arriba a la izquierda: se resta la mitad del tamano para centrarla
    double esquinaX = centroX - pixmap().width() / 2.0;
    double esquinaY = centroY - pixmap().height() / 2.0;
    setPos(esquinaX, esquinaY);
}

// Solo la rafaga termina sola, cuando ya se vio su explosion
bool Obstaculo::termino() const{
    if(tipo != RAFAGA){
        return false;
    }
    return animacion.termino();
}

// La rafaga es una granada mientras sube, antes de explotar
bool Obstaculo::esGranada() const{
    if(tipo != RAFAGA){
        return false;
    }
    if(exploto){
        return false;
    }
    return true;
}

// La granada hace dano si toca al helicoptero mientras sube; ya explotada, solo lastima
// en el fogonazo y la explosion, no en el humo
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

// Las balas atraviesan la explosion de la artilleria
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
