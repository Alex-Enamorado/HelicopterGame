#ifndef PANTALLAHISTORIA_H
#define PANTALLAHISTORIA_H
#include <QWidget>
#include <QLabel>
#include <QTimer>

// Pantalla negra antes del nivel 1: la historia aparece letra por letra.
// ENTER, ESPACIO o un click la muestran completa y, ya completa, empiezan el nivel; ESC vuelve al menu
class PantallaHistoria : public QWidget{
    Q_OBJECT

    public:
        PantallaHistoria(QWidget *widgetPadre = nullptr);

        void empezar();

    signals:
        void terminada();
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;
        void keyPressEvent(QKeyEvent *eventoTeclado) override;
        void mousePressEvent(QMouseEvent *) override;

    private slots:
        void escribirLetra();

    private:
        void avanzar();

        QLabel *textoHistoria;
        QLabel *textoIndicacion;
        QTimer temporizadorLetras;
        QString historia;
        int letrasVisibles = 0;
};

#endif
