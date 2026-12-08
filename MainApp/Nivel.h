#ifndef NIVEL_H
#define NIVEL_H
#include <QString>

// Datos de cada nivel: fondo, meta de civiles, tiempo y que tan seguido salen obstaculos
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
        int separacionMinima = 450;    // distancia entre obstaculos, en pixeles
        int separacionMaxima = 700;
        int probabilidadDron = 30;     // porcentaje de obstaculos que son drones
        double vientoX = 0;            // corriente constante hacia adelante, en px/s
        double vientoY = 0;            // empuje vertical constante, en px/s2 (positivo = hacia abajo)
        double turbulencia = 0;        // fuerza de las rafagas al azar (0 = sin tormenta)
        bool usaCombustible = false;   // en los niveles 2 y 3 hay que repostar
        int probabilidadHeli = 0;      // porcentaje de obstaculos que son helicopteros enemigos
        double intervaloDisparoEnemigo = 4;   // segundos entre disparos de cada enemigo
        int misilesPorOleada = 0;      // 0 = sin misiles
        double intervaloOleada = 20;   // segundos entre una oleada y la siguiente
        bool tieneArtilleria = false;  // el hilo secundario calcula hacia donde dispara
        bool toleranciaCero = false;   // un aterrizaje brusco o un golpe fuerte contra el techo destruye el helicoptero
};

#endif
