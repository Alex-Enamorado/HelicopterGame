#ifndef PANTALLAAUDIO_H
#define PANTALLAAUDIO_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QPushButton>
#include "GestorArchivos.h"
#include "Sonidos.h"

// Pantalla AUDIO: prende o apaga la musica y los efectos y cambia su volumen (0 a 5).
// Se guarda en opciones.txt de la cuenta y mientras esta abierta suena la musica para probar
class PantallaAudio : public QWidget{
    Q_OBJECT

    public:
        PantallaAudio(QWidget *widgetPadre = nullptr);

        void setUsuario(const QString &usuario);
        void actualizar();

    signals:
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;

    private slots:
        void cambiarMusica();
        void cambiarEfectos();
        void bajarMusica();
        void subirMusica();
        void bajarEfectos();
        void subirEfectos();
        void irAlMenu();

    private:
        void mostrarOpciones();

        QPixmap imagenFondo;
        QColor colorCielo;
        QPushButton *botonMusica;
        QPushButton *botonEfectos;
        QLabel *barraMusica;
        QLabel *barraEfectos;
        OpcionesAudio opciones;
        GestorArchivos archivos;
        Sonidos sonidos;   // solo para escuchar como queda
};

#endif
