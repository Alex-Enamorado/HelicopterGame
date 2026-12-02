#ifndef PANTALLARECORDS_H
#define PANTALLARECORDS_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QLineEdit>
#include "GestorArchivos.h"

// Tabla con los 10 mejores puntajes, los mejores tiempos y un buscador por nombre
class PantallaRecords : public QWidget{
    Q_OBJECT

    public:
        explicit PantallaRecords(QWidget *widgetPadre = nullptr);

        void actualizar();

    signals:
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;

    private slots:
        void buscar();

    private:
        QPixmap imagenFondo;
        QColor colorCielo;
        QLabel *tablaRecords;
        QLabel *textoTiempos;
        QLineEdit *campoBuscar;
        QLabel *resultadoBusqueda;
        GestorArchivos archivos;
};

#endif
