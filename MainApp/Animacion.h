#ifndef ANIMACION_H
#define ANIMACION_H
#include <QPixmap>
#include <QString>

const int maximoFrames = 8;   // max frames

// animacion
class Animacion{
    public:
        void cargar(const QString &rutaBase, int cantidad, double segundosEntreFrames, bool seRepite = true, bool reflejar = false, double escala = 2);
        void actualizar(double segundosTranscurridos);
        void reiniciar();
        QPixmap frameActual() const;
        bool termino() const;
        void prepararContornos();
        QPixmap contornoActual() const;

    private:
        QPixmap frames[maximoFrames];
        QPixmap contornos[maximoFrames];   // contornos
        int cantidadFrames = 0;
        int indiceActual = 0;
        double segundosPorFrame = 0.1;
        double tiempoAcumulado = 0;
        bool repetir = true;
        bool terminada = false;   // ya termino
};

#endif
