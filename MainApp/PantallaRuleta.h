#ifndef PANTALLARULETA_H
#define PANTALLARULETA_H
#include <QWidget>
#include <QPixmap>
#include <QColor>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include "Constantes.h"
#include "Ruleta.h"
#include "GestorArchivos.h"

// Pantalla de la ruleta: se gastan monedas para girarla y ganar skins,
// y se elige con cual skin vuela el helicoptero (todo se guarda en skins.txt)
class PantallaRuleta : public QWidget{
    Q_OBJECT

    public:
        explicit PantallaRuleta(QWidget *widgetPadre = nullptr);

        void actualizar();

    signals:
        void volver();

    protected:
        void paintEvent(QPaintEvent *) override;

    private slots:
        void girar();
        void recibirPremio(int skin);
        void elegirSkin(int skin);

    private:
        void mostrarGaraje();

        QPixmap imagenFondo;
        QColor colorCielo;
        Ruleta *ruleta;
        QLabel *textoMonedas;
        QLabel *textoResultado;
        QPushButton *botonGirar;
        QPushButton *botonVolver;
        QPushButton *botonesSkin[cantidadSkins];
        QButtonGroup *grupoSkins;   // da el numero del boton de skin que se toco
        GestorArchivos archivos;
        Garaje garaje;
};

#endif
