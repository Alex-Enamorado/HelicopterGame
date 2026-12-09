#ifndef CONSTANTES_H
#define CONSTANTES_H
#include <QString>

// Medidas de la escena en pixeles
const int anchoEscena = 1024;
const int altoEscena = 600;
const int altoHud = 60;           // franja de arriba para vidas, tiempo y rescatados
const double alturaSuelo = 540;   // linea del suelo dibujada en los fondos
const double limiteCamara = 380;  // si el helicoptero pasa de aqui, se mueve el mundo

const int cantidadNiveles = 3;
// Modo arcade: cada cuantos segundos sube la etapa y cuantos puntos da llegar a la siguiente
const double segundosPorEtapa = 60;
const int bonoEtapa = 250;
const int vidasMaximas = 3;
const int maximoRecords = 10;   // renglones de la tabla de records
const double velocidadAterrizajeSegura = 400;  // px/s; si toca el suelo mas rapido se dana
const double velocidadTechoSegura = 300;        // px/s; si choca contra el techo mas rapido se dana

// Volumen de la musica y de los efectos: de 0 a 5 rayitas, como la barra de la pantalla AUDIO.
// Con 3 suenan como antes (0.3 la musica y 0.45 los efectos)
const int volumenMaximo = 5;
const int volumenInicial = 3;
const double volumenMusicaPorRayita = 0.1;
const double volumenEfectosPorRayita = 0.15;

// Municion: cada disparo gasta una bala y las cajas que flotan en el aire dan mas
const int municionInicial = 15;
const int municionMaxima = 30;
const int balasPorCaja = 15;

// Skins del helicoptero: la 0 es la original y las demas se compran en el SHOP
const int cantidadSkins = 7;
const QString nombresSkins[cantidadSkins] = { "MILITAR", "DESIERTO", "ARTICO", "MARINA",
                                              "RESCATE", "NOCTURNO", "ESPACIAL" };
// Carpeta de los frames de cada skin dentro de recursos.qrc
const QString carpetasSkins[cantidadSkins] = { ":/helicoptero", ":/skins/desert", ":/skins/arctic",
                                               ":/skins/navy", ":/skins/civil", ":/skins/stealth",
                                               ":/skins/space" };
// Monedas que cuesta cada skin (la primera ya es del jugador)
const int preciosSkins[cantidadSkins] = { 0, 100, 150, 200, 400, 750, 999};

// Mejoras que se compran en el SHOP: el arma (disparar con X) y el escudo (con C)
const int cantidadMejoras = 2;
const int mejoraArma = 0;
const int mejoraEscudo = 1;
const QString nombresMejoras[cantidadMejoras] = { "ARMA", "ESCUDO" };
const QString teclasMejoras[cantidadMejoras] = { "X", "C" };
const int preciosMejoras[cantidadMejoras] = { 50, 250};
// Tarjetas del pack: _00 comprada, _01 la que se ve en grande, _02 bloqueada
const QString tarjetasMejoras[cantidadMejoras] = { ":/mejoras/upgrade_weapons_card", ":/mejoras/upgrade_shield_card" };

// Escudo: cuantos segundos dura encendido y cada cuantos segundos se puede volver a usar
const double duracionEscudo = 5;
const double recargaEscudo = 15;
// Monedas que da cada civil rescatado (asi se puede comprar el arma sin haber disparado)
const int monedasPorRescate = 1;

#endif
