#ifndef MENUPRINCIPAL_H
#define MENUPRINCIPAL_H
#include <QWidget>
#include <QPixmap>
#include <QColor>

class MenuPrincipal : public QWidget{
    Q_OBJECT

    public:
        explicit MenuPrincipal(QWidget *widgetPadre = nullptr);

    signals:
        void jugar();
        void instrucciones();
        void salir();

    protected:
        void paintEvent(QPaintEvent *) override;

    private:
        QPixmap imagenFondo;
        QColor colorCielo;
};

#endif
