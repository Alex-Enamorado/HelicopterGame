#ifndef NIVEL_H
#define NIVEL_H
#include <QString>

// nivel
class Nivel{
    public:
        void cargar(int numeroNivel);
        void cargarArcade(int etapa);
        bool esUltimo() const;

        int getNumero() const;
        QString getNombre() const;
        QString getRutaFondo() const;
        QString getRutaBanner() const;
        int getMetaCiviles() const;
        double getTiempoLimite() const;
        int getSeparacionMinima() const;
        int getSeparacionMaxima() const;
        int getProbabilidadDron() const;
        double getVientoX() const;
        double getVientoY() const;
        double getTurbulencia() const;
        bool getUsaCombustible() const;
        int getProbabilidadHeli() const;
        double getIntervaloDisparoEnemigo() const;
        int getMisilesPorOleada() const;
        double getIntervaloOleada() const;
        bool getTieneArtilleria() const;
        bool getToleranciaCero() const;

    private:
        void cargarNivel1();
        void cargarNivel2();
        void cargarNivel3();

        int numero = 1;
        QString nombre;
        QString rutaFondo;
        QString rutaBanner;
        int metaCiviles = 5;
        double tiempoLimite = 120;
        int separacionMinima = 450;    // separacion
        int separacionMaxima = 700;
        int probabilidadDron = 30;     // % drones
        double vientoX = 0;            // viento x
        double vientoY = 0;            // viento y
        double turbulencia = 0;        // rafagas
        bool usaCombustible = false;   // gasolina
        int probabilidadHeli = 0;      // % helis
        double intervaloDisparoEnemigo = 4;   // disparo enemigo
        int misilesPorOleada = 0;      // misiles
        double intervaloOleada = 20;   // entre oleadas
        bool tieneArtilleria = false;  // artilleria
        bool toleranciaCero = false;   // tolerancia cero
};

#endif
