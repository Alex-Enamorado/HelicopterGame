#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H
#include <QStackedWidget>
#include "MenuPrincipal.h"
#include "Juego.h"
#include "VistaJuego.h"

// Ventana de 1024x600 que cambia entre el menu y el juego
class VentanaPrincipal : public QStackedWidget{
    Q_OBJECT

    public:
        explicit VentanaPrincipal(QWidget *widgetPadre = nullptr);

    private slots:
        void iniciarJuego();

    private:
        MenuPrincipal *menuPrincipal;
        Juego *juego;
        VistaJuego *vistaJuego;
};

#endif
