#ifndef CALCULADORAMBIENTE_H
#define CALCULADORAMBIENTE_H
#include <QObject>
#include <QTimer>

// Vive en un hilo secundario (QThread). Calcula el viento, las turbulencias y hacia donde
// dispara la artilleria, y manda el resultado al hilo principal con senales; nunca toca la interfaz.
class CalculadorAmbiente : public QObject{
    Q_OBJECT

    public:
        explicit CalculadorAmbiente(QObject *objetoPadre = nullptr);

    public slots:
        void iniciar();
        void configurar(double vientoX, double vientoY, double nuevaTurbulencia, bool conArtilleria);
        void actualizarRadar(double posicionX, double posicionY, double velocidadX, double velocidadY);

    signals:
        void vientoCalculado(double vientoX, double vientoY);
        void disparoArtilleria(double objetivoX, double objetivoY);

    private slots:
        void calcular();

    private:
        double numeroAlAzar(double minimo, double maximo) const;

        QTimer *temporizador = nullptr;   // se crea en iniciar(), ya dentro del hilo
        double vientoBaseX = 0;
        double vientoBaseY = 0;
        double turbulencia = 0;           // fuerza maxima de las rafagas (0 = sin tormenta)
        double rafagaX = 0;
        double rafagaY = 0;
        double objetivoRafagaX = 0;
        double objetivoRafagaY = 0;
        double tiempoCambioRafaga = 0;

        // Radar: ultima posicion y velocidad del helicoptero que mando el hilo principal
        bool artilleria = false;
        double radarX = 0;
        double radarY = 0;
        double radarVelocidadX = 0;
        double radarVelocidadY = 0;
        double tiempoParaArtilleria = 5;
};

#endif
