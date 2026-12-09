#ifndef GESTORARCHIVOS_H
#define GESTORARCHIVOS_H
#include <QString>
#include <string>
#include "Constantes.h"

// record
struct Record{
    QString nombre;
    int puntaje = 0;
    int nivel = 0;     // nivel
};

// garaje
struct Garaje{
    int monedas = 0;
    int skinActual = 0;
    bool tieneSkin[cantidadSkins];       // skins
    bool tieneMejora[cantidadMejoras];   // mejoras
};

// opciones audio
struct OpcionesAudio{
    bool musica = true;
    int volumenMusica = volumenInicial;
    bool efectos = true;
    int volumenEfectos = volumenInicial;
};

// mejor arcade
struct ResultadoArcade{
    QString nombre;
    int puntaje = 0;
    double segundos = 0;   // tiempo
    int etapa = 1;         // etapa
};

// manejo archivos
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
        // sin using
        std::string rutaDe(const QString &nombreArchivo) const;
        std::string rutaDeCuenta(const QString &nombreArchivo) const;
        QString calcularHuella(const QString &usuario, const QString &clave) const;

        QString carpeta;         // AppData
        QString carpetaCuenta;   // carpeta cuenta
};

#endif
