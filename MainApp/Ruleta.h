#ifndef RULETA_H
#define RULETA_H
#include <QWidget>
#include <QTimer>
#include <QPixmap>
#include "Constantes.h"

// Rueda dibujada con QPainter: un sector por cada skin que se puede ganar y uno con la skin secreta,
// que nunca sale. Gira con una velocidad que baja de a poco (desaceleracion constante) hasta detenerse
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

        // Un sector por cada skin que se puede ganar (la 0 no se sortea) y uno mas para la skin secreta
        static const int cantidadSectores = cantidadSkins;
        static const int sectorSecreto = cantidadSectores - 1;
        QPixmap imagenesSectores[cantidadSectores];
        QTimer temporizador;
        double angulo = 0;       // cuanto esta girada la rueda, en grados (de 0 a 360)
        double velocidad = 0;    // grados por segundo
};

#endif
