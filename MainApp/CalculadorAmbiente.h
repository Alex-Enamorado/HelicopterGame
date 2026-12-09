#ifndef CALCULADORAMBIENTE_H
#define CALCULADORAMBIENTE_H
#include <QObject>
#include <QTimer>

// hilo del ambiente
class CalculadorAmbiente : public QObject{
    Q_OBJECT

    public:
        CalculadorAmbiente(QObject *objetoPadre = nullptr);

    public slots:
        void iniciar();
        void configurar(double vientoX, double vientoY, double nuevaTurbulencia, bool conArtilleria);
        void actualizarRadar(double posicionX, double posicionY, double velocidadX, double velocidadY);

    signals:
        void vientoCalculado(double vientoX, double vientoY);
        void disparoArtilleria(double objetivoX, double objetivoY);
        void guiaMisiles(double objetivoX, double objetivoY);

    private slots:
        void calcular();

    private:
        void calcularGuiaMisiles();
        double numeroAlAzar(double minimo, double maximo) const;

        QTimer *temporizador = nullptr;   // timer
        double vientoBaseX = 0;
        double vientoBaseY = 0;
        double turbulencia = 0;           // fuerza tormenta
        double rafagaX = 0;
        double rafagaY = 0;
        double objetivoRafagaX = 0;
        double objetivoRafagaY = 0;
        double tiempoCambioRafaga = 0;

        // datos radar
        bool artilleria = false;
        double radarX = 0;
        double radarY = 0;
        double radarVelocidadX = 0;
        double radarVelocidadY = 0;
        double tiempoParaArtilleria = 5;
};

#endif
