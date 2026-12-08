#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H
#include <QString>
#include <string>
#include "Constantes.h"

// Un renglon de la tabla de records
struct Record{
    QString nombre;
    int puntaje = 0;
    int nivel = 0;     // nivel al que llego
};

// Monedas del jugador y skins que ya gano en la ruleta (leerGaraje() le pone los valores)
struct Garaje{
    int monedas = 0;
    int skinActual = 0;
    bool tieneSkin[cantidadSkins];   // true si ya se gano esa skin
};

// Lee y escribe los archivos de texto del juego con fstream:
// records.txt (top 10), tiempos.txt (mejor tiempo por nivel), partida.txt (partida guardada),
// progreso.txt (niveles desbloqueados), jugador.txt (ultimo nombre usado) y skins.txt (monedas y skins)
class GestorArchivos{
    public:
        GestorArchivos();

        int leerRecords(Record lista[], int maximo) const;
        int guardarRecord(const QString &nombre, int puntaje, int nivel);
        static void ordenarRecords(Record lista[], int cantidad);
        static int buscarRecord(const Record lista[], int cantidad, const QString &nombre);

        bool leerMejorTiempo(int nivel, QString &nombre, double &segundos) const;
        bool registrarTiempo(int nivel, const QString &nombre, double segundos);

        void guardarPartida(const QString &nombre, int nivel, int puntaje);
        bool cargarPartida(QString &nombre, int &nivel, int &puntaje) const;
        void borrarPartida();

        int leerNivelDesbloqueado() const;
        void desbloquearNivel(int nivel);

        QString leerUltimoJugador() const;
        void guardarUltimoJugador(const QString &nombre);

        Garaje leerGaraje() const;
        void guardarGaraje(const Garaje &garaje);

        static QString limpiarNombre(const QString &nombre);

    private:
        // En el .h se escribe std:: porque aqui no se pone using namespace std
        std::string rutaDe(const QString &nombreArchivo) const;

        QString carpeta;   // carpeta de datos del usuario (AppData en Windows)
};

#endif
