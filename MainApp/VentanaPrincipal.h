#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H
#include <QStackedWidget>
#include "MenuPrincipal.h"
#include "PantallaInstrucciones.h"
#include "Juego.h"
#include "VistaJuego.h"
#include "GestorArchivos.h"

// Ventana de 1024x600 que cambia entre el menu, las instrucciones y el juego
class VentanaPrincipal : public QStackedWidget{
    Q_OBJECT

    public:
        explicit VentanaPrincipal(QWidget *widgetPadre = nullptr);

    private slots:
        void mostrarMenu();
        void mostrarInstrucciones();
        void iniciarJuego();

    private:
        void prepararJugador();

        MenuPrincipal *menuPrincipal;
        PantallaInstrucciones *pantallaInstrucciones;
        Juego *juego;
        VistaJuego *vistaJuego;
        GestorArchivos archivos;
};

#endif
