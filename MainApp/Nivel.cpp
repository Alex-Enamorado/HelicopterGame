#include "Nivel.h"
#include "Constantes.h"

using namespace std;

// Cada nivel pide mas civiles, deja los obstaculos mas juntos y tiene mas drones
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

// Ciudad: 5 civiles, viento en calma y fuego leve
void Nivel::cargarNivel1(){
    nombre = "Zona Urbana Sitiada";
    rutaFondo = ":/fondos/map1_city.png";
    rutaBanner = ":/ui/banner_level_1_00.png";
    metaCiviles = 5;
    tiempoLimite = 120;
    separacionMinima = 450;
    separacionMaxima = 700;
    probabilidadDron = 30;
    // Viento en calma
    vientoX = 0;
    vientoY = 0;
    turbulencia = 0;
    usaCombustible = false;
    // Fuego leve: los drones disparan poco
    probabilidadHeli = 0;
    intervaloDisparoEnemigo = 4;
    misilesPorOleada = 0;
    intervaloOleada = 20;
    tieneArtilleria = false;
    toleranciaCero = false;
}

// Selva: 10 civiles, viento constante, combustible y misiles
void Nivel::cargarNivel2(){
    nombre = "Valle de Conflicto";
    rutaFondo = ":/fondos/map2_jungle.png";
    rutaBanner = ":/ui/banner_level_2_00.png";
    metaCiviles = 10;
    tiempoLimite = 170;
    separacionMinima = 400;
    separacionMaxima = 620;
    probabilidadDron = 45;
    // Viento constante que empuja hacia los obstaculos y un poco hacia abajo
    vientoX = 45;
    vientoY = 120;
    turbulencia = 0;
    // Combustible limitado: hay que recoger bidones en el aire para repostar
    usaCombustible = true;
    probabilidadHeli = 10;
    intervaloDisparoEnemigo = 3;
    // Oleadas pequenas de misiles
    misilesPorOleada = 2;
    intervaloOleada = 20;
    tieneArtilleria = false;
    toleranciaCero = false;
}

// Nieve: 15 civiles, tormenta, artilleria, mas misiles y tolerancia cero
void Nivel::cargarNivel3(){
    nombre = "Base Enemiga bajo Tormenta";
    rutaFondo = ":/fondos/map3_snow.png";
    rutaBanner = ":/ui/banner_level_3_00.png";
    metaCiviles = 15;
    tiempoLimite = 200;
    separacionMinima = 350;
    separacionMaxima = 550;
    probabilidadDron = 45;
    // Tormenta: poco viento de fondo, pero rafagas fuertes que cambian al azar
    vientoX = 30;
    vientoY = 0;
    turbulencia = 450;
    usaCombustible = true;
    probabilidadHeli = 20;
    intervaloDisparoEnemigo = 2.2;
    // Misiles moviles mas seguidos
    misilesPorOleada = 3;
    intervaloOleada = 14;
    // Artilleria pesada y tolerancia cero a los golpes fuertes contra el suelo y el techo
    tieneArtilleria = true;
    toleranciaCero = true;
}

// Modo arcade: ciudad, selva y nieve; al llegar a la nieve (zona del nivel 3) se queda ahi.
// Cada 3 etapas es una vuelta mas y todo es mas dificil.
// Cada zona usa las reglas de su nivel, pero sin meta de civiles ni tiempo limite
void Nivel::cargarArcade(int etapa){
    // Etapas 1 y 2: zonas 1 y 2. De la etapa 3 en adelante, siempre la zona 3
    int zona = etapa;
    if(zona > cantidadNiveles){
        zona = cantidadNiveles;
    }
    // La vuelta cuenta cuantas veces ya pasaron 3 etapas: a la etapa se le restan 3
    // hasta que queda entre 1 y 3 (etapas 1 a 3: vuelta 0, 4 a 6: vuelta 1...)
    int etapasQueQuedan = etapa;
    int vuelta = 0;
    while(etapasQueQuedan > cantidadNiveles){
        etapasQueQuedan = etapasQueQuedan - cantidadNiveles;
        vuelta++;
    }
    cargar(zona);
    nombre = "ARCADE  ETAPA " + QString::number(etapa) + "\n" + nombre;
    rutaBanner = "";   // no hay cartel LEVEL, solo el texto
    metaCiviles = 0;
    tiempoLimite = 0;

    // En cada vuelta los obstaculos salen mas juntos, hay mas enemigos que disparan mas seguido y mas misiles
    separacionMinima = separacionMinima - vuelta * 40;
    if(separacionMinima < 250){
        separacionMinima = 250;
    }
    separacionMaxima = separacionMaxima - vuelta * 50;
    if(separacionMaxima < 350){
        separacionMaxima = 350;
    }
    probabilidadDron = probabilidadDron + vuelta * 5;
    if(probabilidadDron > 55){
        probabilidadDron = 55;
    }
    probabilidadHeli = probabilidadHeli + vuelta * 5;
    if(probabilidadHeli > 30){
        probabilidadHeli = 30;
    }
    intervaloDisparoEnemigo = intervaloDisparoEnemigo - vuelta * 0.3;
    if(intervaloDisparoEnemigo < 1.2){
        intervaloDisparoEnemigo = 1.2;
    }
    misilesPorOleada = misilesPorOleada + vuelta;
    intervaloOleada = intervaloOleada - vuelta * 2;
    if(intervaloOleada < 8){
        intervaloOleada = 8;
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
