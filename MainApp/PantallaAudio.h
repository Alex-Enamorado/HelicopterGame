#ifndef PANTALLAAUDIO_H
#define PANTALLAAUDIO_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QPushButton>
#include "GestorArchivos.h"
#include "Sonidos.h"

// pantalla audio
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
        Sonidos sonidos;   // para probar
};

#endif
