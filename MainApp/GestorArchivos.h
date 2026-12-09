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

// Monedas del jugador, skins y mejoras que ya compro en el SHOP (leerGaraje() le pone los valores)
struct Garaje{
    int monedas = 0;
    int skinActual = 0;
    bool tieneSkin[cantidadSkins];       // true si ya se gano esa skin
    bool tieneMejora[cantidadMejoras];   // true si ya compro el arma o el escudo
};

// Lo que el jugador elige en la pantalla AUDIO (leerOpciones() le pone los valores)
struct OpcionesAudio{
    bool musica = true;
    int volumenMusica = volumenInicial;
    bool efectos = true;
    int volumenEfectos = volumenInicial;
};

// La mejor partida del modo arcade (leerMejorArcade() le pone los valores)
struct ResultadoArcade{
    QString nombre;
    int puntaje = 0;
    double segundos = 0;   // cuanto aguanto
    int etapa = 1;         // etapa a la que llego
};

// Lee y escribe los archivos de texto del juego con fstream.
// Compartidos por todas las cuentas: cuentas.txt (usuarios y la huella de su clave), records.txt (top 10),
// tiempos.txt (mejor tiempo por nivel), arcade.txt (mejor partida del arcade) y jugador.txt (ultima cuenta usada).
// De cada cuenta, en su carpeta cuentas/<usuario>: partida.txt (partida guardada),
// progreso.txt (niveles desbloqueados) y skins.txt (monedas, skins y mejoras)
class GestorArchivos{
    public:
        GestorArchivos();

        void setUsuario(const QString &usuario);
        QString buscarCuenta(const QString &usuario) const;
        bool crearCuenta(const QString &usuario, const QString &clave);
        bool revisarClave(const QString &usuario, const QString &clave) const;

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

        OpcionesAudio leerOpciones() const;
        void guardarOpciones(const OpcionesAudio &opciones);

        bool leerMejorArcade(ResultadoArcade &resultado) const;
        bool guardarArcade(const QString &nombre, int puntaje, double segundos, int etapa);

        static QString limpiarNombre(const QString &nombre);

    private:
        // En el .h se escribe std:: porque aqui no se pone using namespace std
        std::string rutaDe(const QString &nombreArchivo) const;
        std::string rutaDeCuenta(const QString &nombreArchivo) const;
        QString calcularHuella(const QString &usuario, const QString &clave) const;

        QString carpeta;         // carpeta de datos del juego (AppData en Windows)
        QString carpetaCuenta;   // carpeta de la cuenta que inicio sesion
};

#endif
