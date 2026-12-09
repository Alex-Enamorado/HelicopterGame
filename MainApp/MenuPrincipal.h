#ifndef MENUPRINCIPAL_H
#define MENUPRINCIPAL_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QPushButton>

class MenuPrincipal : public QWidget{
    Q_OBJECT

    public:
        MenuPrincipal(QWidget *widgetPadre = nullptr);

        void setNombreJugador(const QString &nombre);
        void setPuedeContinuar(bool hayPartida);

    signals:
        void jugar();
        void arcade();
        void continuar();
        void niveles();
        void records();
        void tienda();
        void audio();
        void instrucciones();
        void salir();
        void cerrarSesion();

    protected:
        void paintEvent(QPaintEvent *) override;

    private:
        QPixmap imagenFondo;
        QColor colorCielo;
        QLabel *textoNombre;
        QPushButton *botonContinuar;
};

#endif
