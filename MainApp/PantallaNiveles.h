#ifndef PANTALLANIVELES_H
#define PANTALLANIVELES_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QPushButton>
#include "Constantes.h"
#include "GestorArchivos.h"

// Pantalla para elegir el nivel; los que todavia no se ganan aparecen bloqueados
class PantallaNiveles : public QWidget{
    Q_OBJECT

    public:
        PantallaNiveles(QWidget *widgetPadre = nullptr);

        void setUsuario(const QString &usuario);
        void actualizar();

    signals:
        void nivelElegido(int numeroNivel);
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;

    private slots:
        void elegirNivel1();
        void elegirNivel2();
        void elegirNivel3();

    private:
        QPixmap imagenFondo;
        QColor colorCielo;
        QPushButton *botonesNivel[cantidadNiveles];
        GestorArchivos archivos;
};

#endif
