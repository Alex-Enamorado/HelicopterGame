#ifndef PANTALLALOGIN_H
#define PANTALLALOGIN_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QLineEdit>
#include "GestorArchivos.h"

// Primera pantalla: se entra con usuario y clave, o se crea una cuenta nueva (cuentas.txt)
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
