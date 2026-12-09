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

// tienda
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
        // slot por skin
        void mostrarSkin0();
        void mostrarSkin1();
        void mostrarSkin2();
        void mostrarSkin3();
        void mostrarSkin4();
        void mostrarSkin5();
        void mostrarSkin6();
        // slot por mejora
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
        int skinMostrada = 0;     // skin grande
        int mejoraMostrada = -1;  // mejora grande
};

#endif
