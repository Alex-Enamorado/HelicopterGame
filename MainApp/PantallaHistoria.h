#ifndef PANTALLAHISTORIA_H
#define PANTALLAHISTORIA_H
#include <QWidget>

// pantalla historia
class PantallaHistoria : public QWidget{
    Q_OBJECT

    public:
        PantallaHistoria(QWidget *widgetPadre = nullptr);

    signals:
        void terminada();
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;
        void keyPressEvent(QKeyEvent *eventoTeclado) override;
        void mousePressEvent(QMouseEvent *) override;
};

#endif
