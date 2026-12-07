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

// Municion: cada disparo gasta una bala y las cajas que flotan en el aire dan mas
const int municionInicial = 30;
const int municionMaxima = 60;
const int balasPorCaja = 15;

// Skins del helicoptero: la 0 es la original y las demas se ganan en la ruleta
const int cantidadSkins = 7;
const char *const nombresSkins[cantidadSkins] = { "MILITAR", "DESIERTO", "ARTICO", "MARINA",
                                                  "RESCATE", "NOCTURNO", "ESPACIAL" };
// Carpeta de los frames de cada skin dentro de recursos.qrc
const char *const carpetasSkins[cantidadSkins] = { ":/helicoptero", ":/skins/desert", ":/skins/arctic",
                                                   ":/skins/navy", ":/skins/civil", ":/skins/stealth",
                                                   ":/skins/space" };
const int precioGiro = 10;          // monedas que cuesta girar la ruleta
const int devolucionRepetida = 5;   // monedas que se devuelven si sale una skin que ya se tenia

#endif
