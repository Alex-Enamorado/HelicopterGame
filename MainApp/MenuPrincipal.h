#ifndef MENUPRINCIPAL_H
#define MENUPRINCIPAL_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLineEdit>

class MenuPrincipal : public QWidget{
    Q_OBJECT

    public:
        explicit MenuPrincipal(QWidget *widgetPadre = nullptr);

        QString getNombreJugador() const;
        void setNombreJugador(const QString &nombre);

    signals:
        void jugar();
        void instrucciones();
        void salir();

    protected:
        void paintEvent(QPaintEvent *) override;

    private:
        QPixmap imagenFondo;
        QColor colorCielo;
        QLineEdit *campoNombre;
};

#endif
