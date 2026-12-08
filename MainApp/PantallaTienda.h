#ifndef PANTALLATIENDA_H
#define PANTALLATIENDA_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include "Constantes.h"
#include "GestorArchivos.h"

// Pantalla SHOP: se compran skins con las monedas que sueltan los enemigos
// y se elige con cual skin vuela el helicoptero (todo se guarda en skins.txt)
class PantallaTienda : public QWidget{
    Q_OBJECT

    public:
        PantallaTienda(QWidget *widgetPadre = nullptr);

        void actualizar();

    signals:
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;

    private slots:
        void comprarOUsar();
        // Sin lambdas: un slot por cada boton de skin
        void mostrarSkin0();
        void mostrarSkin1();
        void mostrarSkin2();
        void mostrarSkin3();
        void mostrarSkin4();
        void mostrarSkin5();
        void mostrarSkin6();

    private:
        QVBoxLayout *crearVistaPrevia();
        QHBoxLayout *crearFilaMonedas();
        QGridLayout *crearCuadriculaSkins();
        void mostrarSkin(int skin);
        void mostrarGaraje();
        void mostrarVistaPrevia();
        void mostrarBotonAccion();

        QPixmap imagenFondo;
        QColor colorCielo;
        QLabel *vistaPrevia;
        QLabel *textoSkinMostrada;
        QLabel *textoMonedas;
        QLabel *textoMensaje;
        QPushButton *botonAccion;
        QPushButton *botonesSkin[cantidadSkins];
        GestorArchivos archivos;
        Garaje garaje;
        int skinMostrada = 0;   // la skin que se ve grande a la izquierda
};

#endif
