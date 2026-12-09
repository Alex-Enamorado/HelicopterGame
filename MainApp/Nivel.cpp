#include "Nivel.h"
#include "Constantes.h"

using namespace std;

// cargar nivel
void Nivel::cargar(int numeroNivel){
    if(numeroNivel < 1){
        numeroNivel = 1;
    }
    if(numeroNivel > cantidadNiveles){
        numeroNivel = 1;
    }
    numero = numeroNivel;

    if(numero == 1){
        cargarNivel1();
    } else if(numero == 2){
        cargarNivel2();
    } else {
        cargarNivel3();
    }
}

// nivel 1
void Nivel::cargarNivel1(){
    nombre = "Zona Urbana Sitiada";
    rutaFondo = ":/fondos/map1_city.png";
    rutaBanner = ":/ui/banner_level_1_00.png";
    metaCiviles = 5;
    tiempoLimite = 120;
    separacionMinima = 450;
    separacionMaxima = 700;
    probabilidadDron = 30;
    // sin viento
    vientoX = 0;
    vientoY = 0;
    turbulencia = 0;
    usaCombustible = false;
    // poco fuego
    probabilidadHeli = 0;
    intervaloDisparoEnemigo = 4;
    misilesPorOleada = 0;
    intervaloOleada = 20;
    tieneArtilleria = false;
    toleranciaCero = false;
}

// nivel 2
void Nivel::cargarNivel2(){
    nombre = "Valle de Conflicto";
    rutaFondo = ":/fondos/map2_jungle.png";
    rutaBanner = ":/ui/banner_level_2_00.png";
    metaCiviles = 10;
    tiempoLimite = 170;
    separacionMinima = 400;
    separacionMaxima = 620;
    probabilidadDron = 45;
    // viento constante
    vientoX = 45;
    vientoY = 120;
    turbulencia = 0;
    // gasolina
    usaCombustible = true;
    probabilidadHeli = 10;
    intervaloDisparoEnemigo = 3;
    // misiles
    misilesPorOleada = 2;
    intervaloOleada = 20;
    tieneArtilleria = false;
    toleranciaCero = false;
}

// nivel 3
void Nivel::cargarNivel3(){
    nombre = "Base Enemiga bajo Tormenta";
    rutaFondo = ":/fondos/map3_snow.png";
    rutaBanner = ":/ui/banner_level_3_00.png";
    metaCiviles = 15;
    tiempoLimite = 200;
    separacionMinima = 350;
    separacionMaxima = 550;
    probabilidadDron = 45;
    // tormenta
    vientoX = 30;
    vientoY = 0;
    turbulencia = 450;
    usaCombustible = true;
    probabilidadHeli = 20;
    intervaloDisparoEnemigo = 2.2;
    // mas misiles
    misilesPorOleada = 3;
    intervaloOleada = 14;
    // artilleria
    tieneArtilleria = true;
    toleranciaCero = true;
}

// modo arcade
void Nivel::cargarArcade(int etapa){
    // zona
    int zona = etapa;
    if(zona > cantidadNiveles){
        zona = cantidadNiveles;
    }
    cargar(zona);
    nombre = "ARCADE  ETAPA " + QString::number(etapa) + "\n" + nombre;
    rutaBanner = "";   // sin cartel
    metaCiviles = 0;
    tiempoLimite = 0;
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

double Nivel::getVientoX() const{
    return vientoX;
}

double Nivel::getVientoY() const{
    return vientoY;
}

double Nivel::getTurbulencia() const{
    return turbulencia;
}

bool Nivel::getUsaCombustible() const{
    return usaCombustible;
}

int Nivel::getProbabilidadHeli() const{
    return probabilidadHeli;
}

double Nivel::getIntervaloDisparoEnemigo() const{
    return intervaloDisparoEnemigo;
}

int Nivel::getMisilesPorOleada() const{
    return misilesPorOleada;
}

double Nivel::getIntervaloOleada() const{
    return intervaloOleada;
}

bool Nivel::getTieneArtilleria() const{
    return tieneArtilleria;
}

bool Nivel::getToleranciaCero() const{
    return toleranciaCero;
}
