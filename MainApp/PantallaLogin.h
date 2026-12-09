#ifndef PANTALLALOGIN_H
#define PANTALLALOGIN_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QLineEdit>
#include "GestorArchivos.h"

// pantalla login
class PantallaLogin : public QWidget{
    Q_OBJECT

    public:
        PantallaLogin(QWidget *widgetPadre = nullptr);

        void actualizar();

    signals:
        void sesionIniciada(const QString &usuario);
        void salir();

    protected:
        void paintEvent(QPaintEvent *) override;

    private slots:
        void entrar();
        void crearCuenta();

    private:
        bool usuarioValido(const QString &usuario) const;

        QPixmap imagenFondo;
        QColor colorCielo;
        QLineEdit *campoUsuario;
        QLineEdit *campoClave;
        QLabel *textoMensaje;
        GestorArchivos archivos;
};

#endif
