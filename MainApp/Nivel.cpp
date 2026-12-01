#include "Nivel.h"
#include "Constantes.h"

using namespace std;

// Cada nivel pide mas civiles, deja los obstaculos mas juntos y tiene mas drones
void Nivel::cargar(int numeroNivel){
    if(numeroNivel < 1 || numeroNivel > cantidadNiveles){
        numeroNivel = 1;
    }
    numero = numeroNivel;

    if(numero == 1){
        nombre = "Zona Urbana Sitiada";
        rutaFondo = ":/fondos/map1_city.png";
        rutaBanner = ":/ui/banner_level_1_00.png";
        metaCiviles = 5;
        tiempoLimite = 120;
        separacionMinima = 450;
        separacionMaxima = 700;
        probabilidadDron = 30;
    } else if(numero == 2){
        nombre = "Valle de Conflicto";
        rutaFondo = ":/fondos/map2_jungle.png";
        rutaBanner = ":/ui/banner_level_2_00.png";
        metaCiviles = 10;
        tiempoLimite = 150;
        separacionMinima = 400;
        separacionMaxima = 620;
        probabilidadDron = 45;
    } else {
        nombre = "Base Enemiga bajo Tormenta";
        rutaFondo = ":/fondos/map3_snow.png";
        rutaBanner = ":/ui/banner_level_3_00.png";
        metaCiviles = 15;
        tiempoLimite = 180;
        separacionMinima = 350;
        separacionMaxima = 550;
        probabilidadDron = 60;
    }
}

bool Nivel::esUltimo() const{
    return numero == cantidadNiveles;
}

int Nivel::getNumero() const{
    return numero;
}

QString Nivel::getNombre() const{
    return nombre;
}

QString Nivel::getRutaFondo() const{
    return rutaFondo;
}

QString Nivel::getRutaBanner() const{
    return rutaBanner;
}

int Nivel::getMetaCiviles() const{
    return metaCiviles;
}

double Nivel::getTiempoLimite() const{
    return tiempoLimite;
}

int Nivel::getSeparacionMinima() const{
    return separacionMinima;
}

int Nivel::getSeparacionMaxima() const{
    return separacionMaxima;
}

int Nivel::getProbabilidadDron() const{
    return probabilidadDron;
}
