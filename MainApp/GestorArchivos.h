#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H
#include <QString>
#include <string>

// Un renglon de la tabla de records
struct Record{
    QString nombre;
    int puntaje = 0;
    int nivel = 0;     // nivel al que llego
};

// Lee y escribe los archivos de texto del juego con fstream:
// records.txt (top 10), tiempos.txt (mejor tiempo por nivel), partida.txt (partida guardada),
// progreso.txt (niveles desbloqueados) y jugador.txt (ultimo nombre usado)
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

        static QString limpiarNombre(const QString &nombre);

    private:
        std::string rutaDe(const QString &nombreArchivo) const;

        QString carpeta;   // carpeta de datos del usuario (AppData en Windows)
};

#endif
