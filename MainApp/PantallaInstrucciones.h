#ifndef PANTALLAINSTRUCCIONES_H
#define PANTALLAINSTRUCCIONES_H
#include <QWidget>
#include <QPixmap>
#include <QColor>

// Explica los controles y el objetivo del juego
class PantallaInstrucciones : public QWidget{
    Q_OBJECT

    public:
        explicit PantallaInstrucciones(QWidget *widgetPadre = nullptr);

    signals:
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;

    private:
        QPixmap imagenFondo;
        QColor colorCielo;
};

#endif
