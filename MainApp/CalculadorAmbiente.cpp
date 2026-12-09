#include "CalculadorAmbiente.h"
#include "Constantes.h"
#include <QRandomGenerator>

using namespace std;

// cada 50 ms
const double pasoAmbiente = 0.05;
// adelanto misiles
const double anticipacionMisiles = 0.3;

CalculadorAmbiente::CalculadorAmbiente(QObject *objetoPadre)
    : QObject(objetoPadre){
}

// arranca timer
void CalculadorAmbiente::iniciar(){
    temporizador = new QTimer(this);
    connect(temporizador, &QTimer::timeout, this, &CalculadorAmbiente::calcular);
    temporizador->start(50);
}

// datos del nivel
void CalculadorAmbiente::configurar(double vientoX, double vientoY, double nuevaTurbulencia, bool conArtilleria){
    vientoBaseX = vientoX;
    vientoBaseY = vientoY;
    turbulencia = nuevaTurbulencia;
    artilleria = conArtilleria;
    tiempoParaArtilleria = 5;   // primer disparo
    rafagaX = 0;
    rafagaY = 0;
    objetivoRafagaX = 0;
    objetivoRafagaY = 0;
    tiempoCambioRafaga = 0;
}

// radar
void CalculadorAmbiente::actualizarRadar(double posicionX, double posicionY, double velocidadX, double velocidadY){
    radarX = posicionX;
    radarY = posicionY;
    radarVelocidadX = velocidadX;
    radarVelocidadY = velocidadY;
}

// calculo viento
void CalculadorAmbiente::calcular(){
    if(turbulencia > 0){
        tiempoCambioRafaga -= pasoAmbiente;
        if(tiempoCambioRafaga <= 0){
            // cambia tormenta
            objetivoRafagaX = numeroAlAzar(-0.3, 0.3) * turbulencia;
            objetivoRafagaY = numeroAlAzar(-1.0, 1.0) * turbulencia;
            tiempoCambioRafaga = numeroAlAzar(0.4, 1.4);
        }
    } else {
        objetivoRafagaX = 0;
        objetivoRafagaY = 0;
    }

    // suavizar rafaga
    rafagaX += (objetivoRafagaX - rafagaX) * 0.2;
    rafagaY += (objetivoRafagaY - rafagaY) * 0.2;

    emit vientoCalculado(vientoBaseX + rafagaX, vientoBaseY + rafagaY);

    calcularGuiaMisiles();

    // apunta artilleria
    if(artilleria){
        tiempoParaArtilleria -= pasoAmbiente;
        if(tiempoParaArtilleria <= 0){
            tiempoParaArtilleria = numeroAlAzar(3.0, 5.0);
            // adelanto
            double adelantoX = radarVelocidadX * 0.6;
            double adelantoY = radarVelocidadY * 0.6;
            // error
            double errorX = numeroAlAzar(-80, 80);
            double errorY = numeroAlAzar(-80, 80);
            double objetivoX = radarX + adelantoX + errorX;
            double objetivoY = radarY + adelantoY + errorY;
            emit disparoArtilleria(objetivoX, objetivoY);
        }
    }
}

// guia misiles
void CalculadorAmbiente::calcularGuiaMisiles(){
    double objetivoX = radarX;
    double objetivoY = radarY + radarVelocidadY * anticipacionMisiles;

    // limites
    if(objetivoY < altoHud + 20){
        objetivoY = altoHud + 20;
    }
    if(objetivoY > alturaSuelo - 20){
        objetivoY = alturaSuelo - 20;
    }
    emit guiaMisiles(objetivoX, objetivoY);
}

// numero random
double CalculadorAmbiente::numeroAlAzar(double minimo, double maximo) const{
    return minimo + QRandomGenerator::global()->generateDouble() * (maximo - minimo);
}
