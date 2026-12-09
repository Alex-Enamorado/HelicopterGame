#ifndef CONSTANTES_H
#define CONSTANTES_H
#include <QString>

// tamano pantalla
const int anchoEscena = 1024;
const int altoEscena = 600;
const int altoHud = 60;           // alto hud
const double alturaSuelo = 540;   // suelo
const double limiteCamara = 380;  // camara

const int cantidadNiveles = 3;
// modo arcade
const double segundosPorEtapa = 60;
const int bonoEtapa = 250;
const int vidasMaximas = 3;
const int maximoRecords = 10;   // top 10
const double velocidadAterrizajeSegura = 400;  // en px/s
const double velocidadTechoSegura = 300;        // en px/s

// volumen
const int volumenMaximo = 5;
const int volumenInicial = 3;
const double volumenMusicaPorRayita = 0.1;
const double volumenEfectosPorRayita = 0.15;

// balas
const int municionInicial = 15;
const int municionMaxima = 30;
const int balasPorCaja = 15;

// skins
const int cantidadSkins = 7;
const QString nombresSkins[cantidadSkins] = { "MILITAR", "DESIERTO", "ARTICO", "MARINA",
                                              "RESCATE", "NOCTURNO", "ESPACIAL" };
// carpetas skins
const QString carpetasSkins[cantidadSkins] = { ":/helicoptero", ":/skins/desert", ":/skins/arctic",
                                               ":/skins/navy", ":/skins/civil", ":/skins/stealth",
                                               ":/skins/space" };
// precios
const int preciosSkins[cantidadSkins] = { 0, 100, 150, 200, 400, 750, 999};

// mejoras
const int cantidadMejoras = 2;
const int mejoraArma = 0;
const int mejoraEscudo = 1;
const QString nombresMejoras[cantidadMejoras] = { "ARMA", "ESCUDO" };
const QString teclasMejoras[cantidadMejoras] = { "X", "C" };
const int preciosMejoras[cantidadMejoras] = { 50, 250};
// imagenes mejoras
const QString tarjetasMejoras[cantidadMejoras] = { ":/mejoras/upgrade_weapons_card", ":/mejoras/upgrade_shield_card" };

// escudo
const double duracionEscudo = 5;
const double recargaEscudo = 15;
// monedas
const int monedasPorRescate = 1;

#endif
