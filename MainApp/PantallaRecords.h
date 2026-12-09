#ifndef PANTALLARECORDS_H
#define PANTALLARECORDS_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QLineEdit>
#include "GestorArchivos.h"

// pantalla records
class PantallaRecords : public QWidget{
    Q_OBJECT

    public:
        PantallaRecords(QWidget *widgetPadre = nullptr);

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
