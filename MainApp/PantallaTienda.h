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

// Pantalla SHOP: con las monedas se compran skins y mejoras (el arma y el escudo)
// y se elige con cual skin vuela el helicoptero (todo se guarda en skins.txt)
class PantallaTienda : public QWidget{
    Q_OBJECT

    public:
        PantallaTienda(QWidget *widgetPadre = nullptr);

        void setUsuario(const QString &usuario);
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
        // Un slot por cada boton de mejora
        void mostrarMejora0();
        void mostrarMejora1();

    private:
        QVBoxLayout *crearVistaPrevia();
        QHBoxLayout *crearFilaMonedas();
        QGridLayout *crearCuadriculaSkins();
        QHBoxLayout *crearFilaMejoras();
        void mostrarSkin(int skin);
        void mostrarMejora(int mejora);
        void mostrarGaraje();
        void mostrarBotonesSkins();
        void mostrarBotonesMejoras();
        void mostrarVistaPrevia();
        void mostrarBotonAccion();
        void comprarMejora();
        QString descripcionMejora(int mejora) const;

        QPixmap imagenFondo;
        QColor colorCielo;
        QLabel *vistaPrevia;
        QLabel *textoSkinMostrada;
        QLabel *textoMonedas;
        QLabel *textoMensaje;
        QPushButton *botonAccion;
        QPushButton *botonesSkin[cantidadSkins];
        QPushButton *botonesMejora[cantidadMejoras];
        GestorArchivos archivos;
        Garaje garaje;
        int skinMostrada = 0;     // la skin que se ve grande a la izquierda
        int mejoraMostrada = -1;  // la mejora que se ve grande (-1 = se ve una skin)
};

#endif
