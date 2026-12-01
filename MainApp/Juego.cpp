#include "Juego.h"
#include "Constantes.h"
#include <QRandomGenerator>

using namespace std;

Juego::Juego(QObject *objetoPadre)
    : QGraphicsScene(0, 0, anchoEscena, altoEscena, objetoPadre),
      fondo(this), gestorObstaculos(this), hud(this){
    // Casi todo se mueve en cada cuadro, asi que no conviene que la escena indexe los items
    setItemIndexMethod(QGraphicsScene::NoIndex);
    // Color de la franja de arriba, donde va el HUD
    setBackgroundBrush(QColor(16, 24, 56));

    // La escena se encarga de borrar el helicoptero cuando se destruye
    helicoptero = new Helicoptero();
    helicoptero->setZValue(3);
    addItem(helicoptero);

    connect(&temporizadorJuego, &QTimer::timeout, this, &Juego::actualizarCuadro);
}

void Juego::iniciar(){
    reiniciarPartida();
    relojEntreCuadros.start();
    nanosegundosAnteriores = 0;
    temporizadorJuego.start(16);
}

void Juego::detener(){
    temporizadorJuego.stop();
}

// Deja todo como al principio del nivel
void Juego::reiniciarPartida(){
    gestorObstaculos.vaciar();
    soltarTeclas();
    // El helicoptero empieza apoyado en el suelo, listo para despegar
    helicoptero->reiniciar(150, 0);
    helicoptero->aterrizar(alturaSuelo);
    fondo.cargar(":/fondos/map1_city.png");

    estado = JUGANDO;
    vidas = vidasMaximas;
    rescatados = 0;
    tiempoRestante = 120;
    distanciaParaSiguiente = 300;

    hud.ocultarMensaje();
    hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, 1);
}

// Se ejecuta cada 16 ms aproximadamente
void Juego::actualizarCuadro(){
    // Se usan nanosegundos: con restart() en milisegundos enteros se perdia
    // la fraccion de cada cuadro y el cronometro se atrasaba cerca de un 3%
    qint64 nanosegundosActuales = relojEntreCuadros.nsecsElapsed();
    double segundosTranscurridos = (nanosegundosActuales - nanosegundosAnteriores) / 1000000000.0;
    nanosegundosAnteriores = nanosegundosActuales;

    // Si la ventana se congela un momento, se evita un salto muy grande
    if(segundosTranscurridos > 0.05){
        segundosTranscurridos = 0.05;
    }

    // El helicoptero se sigue actualizando al perder, para que se vea la caida
    helicoptero->actualizar(segundosTranscurridos);
    revisarLimites();

    if(estado != JUGANDO){
        return;
    }

    double avance = moverCamara();
    fondo.desplazar(avance);
    gestorObstaculos.actualizar(segundosTranscurridos, avance);
    generarElementos(avance);
    revisarColisiones();

    tiempoRestante -= segundosTranscurridos;
    if(tiempoRestante <= 0){
        tiempoRestante = 0;
        perder("Se acabo el tiempo");
    }

    hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, 1);
}

// El techo es la franja del HUD y el suelo es la calle del fondo
void Juego::revisarLimites(){
    if(helicoptero->y() < altoHud){
        helicoptero->tocarTecho(altoHud);
    }
    if(helicoptero->y() + helicoptero->pixmap().height() > alturaSuelo){
        // Tolerancia de velocidad: si llega al suelo muy rapido, el golpe lo dana
        bool llegoMuyRapido = helicoptero->getVelocidadY() > velocidadAterrizajeSegura;
        if(estado == JUGANDO && llegoMuyRapido && !helicoptero->esInvulnerable()){
            recibirDanio("Aterrizaje brusco");
        }
        helicoptero->aterrizar(alturaSuelo);
    }
}

// Si el helicoptero pasa el limite de la camara, se queda ahi y avanza el mundo.
// Devuelve cuantos pixeles se movio el mundo en este cuadro.
double Juego::moverCamara(){
    double avance = 0;
    if(helicoptero->x() > limiteCamara){
        avance = helicoptero->x() - limiteCamara;
        helicoptero->setX(limiteCamara);
    }
    return avance;
}

// Cada cierta distancia recorrida aparece un obstaculo nuevo por la derecha
void Juego::generarElementos(double avance){
    distanciaParaSiguiente -= avance;
    if(distanciaParaSiguiente > 0){
        return;
    }

    gestorObstaculos.crearObstaculo(30);
    distanciaParaSiguiente = QRandomGenerator::global()->bounded(450, 700);
}

// collidesWithItem compara la forma real de los sprites (solo los pixeles visibles)
void Juego::revisarColisiones(){
    if(helicoptero->esInvulnerable()){
        return;
    }

    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo != nullptr && helicoptero->collidesWithItem(obstaculo)){
            // El dron se destruye al chocar; la torre y la casa se quedan
            if(obstaculo->esDestructible()){
                gestorObstaculos.destruir(i);
            }
            recibirDanio("Choque con un obstaculo");
            return;
        }
    }
}

void Juego::recibirDanio(const QString &causa){
    vidas--;
    if(vidas <= 0){
        vidas = 0;
        helicoptero->destruir();
        perder(causa + "\nEl helicoptero fue destruido");
    } else {
        helicoptero->recibirGolpe();
    }
}

void Juego::perder(const QString &causa){
    estado = PERDIDO;
    soltarTeclas();
    hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, 1);
    hud.mostrarMensaje(":/ui/banner_game_over_00.png",
                       causa + "\n\nENTER: reintentar\nESC: volver al menu");
}

void Juego::procesarTecla(int codigoTecla, bool estaPresionada){
    if(codigoTecla == Qt::Key_Escape && estaPresionada){
        emit salirAlMenu();
        return;
    }
    if(codigoTecla == Qt::Key_Return && estaPresionada && estado != JUGANDO){
        reiniciarPartida();
        return;
    }

    // Las teclas de vuelo solo funcionan mientras se esta jugando
    if(estado != JUGANDO){
        return;
    }

    switch(codigoTecla){
        case Qt::Key_Space: {
            teclaEspacioPresionada = estaPresionada;
            helicoptero->setImpulso(teclaEspacioPresionada || teclaFlechaArribaPresionada);
            break;
        }
        case Qt::Key_Up: {
            teclaFlechaArribaPresionada = estaPresionada;
            helicoptero->setImpulso(teclaEspacioPresionada || teclaFlechaArribaPresionada);
            break;
        }
        case Qt::Key_Down: {
            helicoptero->setAbajo(estaPresionada);
            break;
        }
        case Qt::Key_Left: {
            helicoptero->setIzquierda(estaPresionada);
            break;
        }
        case Qt::Key_Right: {
            helicoptero->setDerecha(estaPresionada);
            break;
        }
    }
}

// Apaga todas las teclas, por ejemplo cuando la ventana pierde el foco
void Juego::soltarTeclas(){
    teclaEspacioPresionada = false;
    teclaFlechaArribaPresionada = false;
    helicoptero->setImpulso(false);
    helicoptero->setAbajo(false);
    helicoptero->setIzquierda(false);
    helicoptero->setDerecha(false);
}
