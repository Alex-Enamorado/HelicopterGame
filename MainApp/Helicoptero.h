#ifndef HELICOPTERO_H
#define HELICOPTERO_H
#include <QGraphicsPixmapItem>
#include "Animacion.h"

// Helicoptero del jugador: toda la fisica del vuelo y sus animaciones
class Helicoptero : public QGraphicsPixmapItem{
    public:
        Helicoptero();

        void cargarSkin(const QString &carpeta);
        void reiniciar(double posicionX, double posicionY);
        void actualizar(double segundosTranscurridos);
        void aterrizar(double alturaDelSuelo);
        void tocarTecho(double alturaDelTecho);

        void setImpulso(bool estaActivo);
        void setAbajo(bool estaActivo);
        void setIzquierda(bool estaActivo);
        void setDerecha(bool estaActivo);
        void setViento(double vientoHorizontal, double vientoVertical);
        void setSinCombustible(bool estaVacio);
        bool estaSinCombustible() const;
        bool estaEmpujando() const;

        void recibirGolpe();
        void destruir();
        bool esInvulnerable() const;
        bool estaDestruido() const;
        double getVelocidadY() const;
        double getVelocidadX() const;

    private:
        void moverVertical(double segundosTranscurridos);
        void moverHorizontal(double segundosTranscurridos, bool estabaApoyado);
        void calcularInclinacion(double segundosTranscurridos);
        void revisarBordes();
        void elegirAnimacion();

        double velocidadY = 0;
        double velocidadX = 0;

        double gravedad = 900;
        double empuje = 1800;
        double velocidadMaximaY = 450;

        double aceleracionX = 1500;
        double friccion = 1200;
        double velocidadMaximaX = 350;

        bool impulsoActivo = false;
        bool abajoActivo = false;
        bool izquierdaActiva = false;
        bool derechaActiva = false;

        double rotacionActual = 0;
        double rotacionMaxima = 18;

        // Viento que calcula el hilo: X mueve como una corriente (px/s), Y empuja como aceleracion (px/s2)
        double vientoX = 0;
        double vientoY = 0;
        bool apoyado = false;          // en el suelo el viento no lo arrastra de lado
        bool sinCombustible = false;   // sin combustible el rotor no empuja

        // Animaciones del sprite; animacionActual apunta a una de ellas
        Animacion animacionQuieto;
        Animacion animacionAvanzar;
        Animacion animacionFrenar;
        Animacion animacionSubir;
        Animacion animacionBajar;
        Animacion animacionDanado;
        Animacion animacionChoque;
        Animacion *animacionActual;

        bool destruido = false;
        double tiempoInvulnerable = 0;
};

#endif
