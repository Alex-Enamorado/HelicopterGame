#ifndef ANIMACION_H
#define ANIMACION_H
#include <QPixmap>
#include <QString>

const int maximoFrames = 8;   // ninguna animacion del pack tiene mas frames

// Guarda los frames de una animacion y decide cual mostrar segun el tiempo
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
        QPixmap contornos[maximoFrames];   // contorno rojo de cada frame, si se pidio con prepararContornos()
        int cantidadFrames = 0;
        int indiceActual = 0;
        double segundosPorFrame = 0.1;
        double tiempoAcumulado = 0;
        bool repetir = true;
        bool terminada = false;   // solo cambia en las que no se repiten
};

#endif
