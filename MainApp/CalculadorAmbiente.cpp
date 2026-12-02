#include "CalculadorAmbiente.h"
#include <QRandomGenerator>

using namespace std;

// Paso de tiempo del calculo, en segundos (el temporizador del hilo va cada 50 ms)
const double pasoAmbiente = 0.05;

CalculadorAmbiente::CalculadorAmbiente(QObject *objetoPadre)
    : QObject(objetoPadre){
}

// Se llama con la senal started() del hilo, asi el QTimer nace dentro del hilo secundario
void CalculadorAmbiente::iniciar(){
    temporizador = new QTimer(this);
    connect(temporizador, &QTimer::timeout, this, &CalculadorAmbiente::calcular);
    temporizador->start(50);
}

// El hilo principal manda los datos del nivel con una senal (conexion encolada)
void CalculadorAmbiente::configurar(double vientoX, double vientoY, double nuevaTurbulencia, bool conArtilleria){
    vientoBaseX = vientoX;
    vientoBaseY = vientoY;
    turbulencia = nuevaTurbulencia;
    artilleria = conArtilleria;
    tiempoParaArtilleria = 5;   // el primer disparo llega cuando ya se escondio el cartel del nivel
    rafagaX = 0;
    rafagaY = 0;
    objetivoRafagaX = 0;
    objetivoRafagaY = 0;
    tiempoCambioRafaga = 0;
}

// El hilo principal manda en cada cuadro donde esta el helicoptero y a que velocidad va
void CalculadorAmbiente::actualizarRadar(double posicionX, double posicionY, double velocidadX, double velocidadY){
    radarX = posicionX;
    radarY = posicionY;
    radarVelocidadX = velocidadX;
    radarVelocidadY = velocidadY;
}

// Se ejecuta cada 50 ms dentro del hilo secundario
void CalculadorAmbiente::calcular(){
    if(turbulencia > 0){
        tiempoCambioRafaga -= pasoAmbiente;
        if(tiempoCambioRafaga <= 0){
            // Cada cierto tiempo la tormenta cambia de direccion y de fuerza
            objetivoRafagaX = numeroAlAzar(-0.3, 0.3) * turbulencia;
            objetivoRafagaY = numeroAlAzar(-1.0, 1.0) * turbulencia;
            tiempoCambioRafaga = numeroAlAzar(0.4, 1.4);
        }
    } else {
        objetivoRafagaX = 0;
        objetivoRafagaY = 0;
    }

    // La rafaga actual se acerca poco a poco a la nueva para que no haya saltos
    rafagaX += (objetivoRafagaX - rafagaX) * 0.2;
    rafagaY += (objetivoRafagaY - rafagaY) * 0.2;

    emit vientoCalculado(vientoBaseX + rafagaX, vientoBaseY + rafagaY);

    // Artilleria: apunta adonde va a estar el helicoptero en 0.6 s, con un poco de error
    if(artilleria){
        tiempoParaArtilleria -= pasoAmbiente;
        if(tiempoParaArtilleria <= 0){
            tiempoParaArtilleria = numeroAlAzar(3.0, 5.0);
            double objetivoX = radarX + radarVelocidadX * 0.6 + numeroAlAzar(-80, 80);
            double objetivoY = radarY + radarVelocidadY * 0.6 + numeroAlAzar(-80, 80);
            emit disparoArtilleria(objetivoX, objetivoY);
        }
    }
}

// QRandomGenerator::global() se puede usar desde cualquier hilo
double CalculadorAmbiente::numeroAlAzar(double minimo, double maximo) const{
    return minimo + QRandomGenerator::global()->generateDouble() * (maximo - minimo);
}
