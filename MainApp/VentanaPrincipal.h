#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H
#include <QStackedWidget>
#include "MenuPrincipal.h"
#include "PantallaInstrucciones.h"
#include "PantallaNiveles.h"
#include "PantallaRecords.h"
#include "PantallaRuleta.h"
#include "Juego.h"
#include "VistaJuego.h"
#include "GestorArchivos.h"

// Ventana de 1024x600 que cambia entre el menu, las instrucciones, los niveles, los records, la ruleta y el juego
class VentanaPrincipal : public QStackedWidget{
    Q_OBJECT

    public:
        explicit VentanaPrincipal(QWidget *widgetPadre = nullptr);

    private slots:
        void mostrarMenu();
        void mostrarInstrucciones();
        void iniciarJuego();
        void continuarPartida();
        void mostrarNiveles();
        void mostrarRecords();
        void mostrarRuleta();
        void jugarNivel(int numeroNivel);

    private:
        void prepararJugador();
        void empezarPartida(int numeroNivel, int puntajeInicial);
        void revisarPartidaGuardada();

        MenuPrincipal *menuPrincipal;
        PantallaInstrucciones *pantallaInstrucciones;
        PantallaNiveles *pantallaNiveles;
        PantallaRecords *pantallaRecords;
        PantallaRuleta *pantallaRuleta;
        Juego *juego;
        VistaJuego *vistaJuego;
        GestorArchivos archivos;
};

#endif
