#ifndef PANTALLARULETA_H
#define PANTALLARULETA_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QPushButton>
#include <QHBoxLayout>
#include <QGridLayout>
#include "Constantes.h"
#include "Ruleta.h"
#include "GestorArchivos.h"

// Pantalla de la ruleta: se gastan monedas para girarla y ganar skins,
// y se elige con cual skin vuela el helicoptero (todo se guarda en skins.txt)
class PantallaRuleta : public QWidget{
    Q_OBJECT

    public:
        PantallaRuleta(QWidget *widgetPadre = nullptr);

        void actualizar();

    signals:
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;

    private slots:
        void girar();
        void recibirPremio(int skin);
        // Sin lambdas: un slot por cada boton de skin
        void elegirSkin0();
        void elegirSkin1();
        void elegirSkin2();
        void elegirSkin3();
        void elegirSkin4();
        void elegirSkin5();
        void elegirSkin6();

    private:
        QHBoxLayout *crearFilaMonedas();
        QGridLayout *crearCuadriculaSkins();
        void elegirSkin(int skin);
        void mostrarGaraje();

        QPixmap imagenFondo;
        QColor colorCielo;
        Ruleta *ruleta;
        QLabel *textoMonedas;
        QLabel *textoResultado;
        QPushButton *botonGirar;
        QPushButton *botonVolver;
        QPushButton *botonesSkin[cantidadSkins];
        GestorArchivos archivos;
        Garaje garaje;
};

#endif
