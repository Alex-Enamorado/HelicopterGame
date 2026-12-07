#ifndef MENUPRINCIPAL_H
#define MENUPRINCIPAL_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLineEdit>
#include <QPushButton>

class MenuPrincipal : public QWidget{
    Q_OBJECT

    public:
        explicit MenuPrincipal(QWidget *widgetPadre = nullptr);

        QString getNombreJugador() const;
        void setNombreJugador(const QString &nombre);
        void setPuedeContinuar(bool hayPartida);

    signals:
        void jugar();
        void continuar();
        void niveles();
        void records();
        void ruleta();
        void instrucciones();
        void salir();

    protected:
        void paintEvent(QPaintEvent *) override;

    private:
        QPixmap imagenFondo;
        QColor colorCielo;
        QLineEdit *campoNombre;
        QPushButton *botonContinuar;
};

#endif
