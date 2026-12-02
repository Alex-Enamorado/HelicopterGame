#ifndef CONSTANTES_H
#define CONSTANTES_H

// Medidas de la escena en pixeles
const int anchoEscena = 1024;
const int altoEscena = 600;
const int altoHud = 60;           // franja de arriba para vidas, tiempo y rescatados
const double alturaSuelo = 540;   // linea del suelo dibujada en los fondos
const double limiteCamara = 380;  // si el helicoptero pasa de aqui, se mueve el mundo

const int cantidadNiveles = 3;
const int vidasMaximas = 3;
const int maximoRecords = 10;   // renglones de la tabla de records
const double velocidadAterrizajeSegura = 300;  // px/s; si toca el suelo mas rapido se dana

#endif
