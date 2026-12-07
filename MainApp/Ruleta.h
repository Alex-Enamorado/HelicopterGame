#ifndef RULETA_H
#define RULETA_H
#include <QWidget>
#include <QTimer>
#include <QPixmap>
#include "Constantes.h"

// Rueda dibujada con QPainter: un sector por cada skin que se puede ganar.
// Gira con una velocidad que baja de a poco (desaceleracion constante) hasta detenerse
class Ruleta : public QWidget{
    Q_OBJECT

    public:
        explicit Ruleta(QWidget *widgetPadre = nullptr);

        void girar();
        bool estaGirando() const;

    signals:
        void premioObtenido(int skin);

    protected:
        void paintEvent(QPaintEvent *) override;

    private slots:
        void avanzarGiro();

    private:
        int sectorEnFlecha() const;

        static const int cantidadSectores = cantidadSkins - 1;   // la skin 0 no se sortea
        QPixmap imagenesSkins[cantidadSectores];
        QTimer temporizador;
        double angulo = 0;       // cuanto esta girada la rueda, en grados (de 0 a 360)
        double velocidad = 0;    // grados por segundo
};

#endif
