#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H
#include <QStackedWidget>
#include "PantallaLogin.h"
#include "MenuPrincipal.h"
#include "PantallaInstrucciones.h"
#include "PantallaNiveles.h"
#include "PantallaRecords.h"
#include "PantallaTienda.h"
#include "PantallaAudio.h"
#include "Juego.h"
#include "VistaJuego.h"
#include "GestorArchivos.h"

// Ventana de 1024x600 que cambia entre la pantalla de entrar, el menu, las instrucciones, los niveles, los records, el shop,
// el audio y el juego
// (por niveles o en modo arcade)
class VentanaPrincipal : public QStackedWidget{
    Q_OBJECT

    public:
        VentanaPrincipal(QWidget *widgetPadre = nullptr);

    private slots:
        void iniciarSesion(const QString &usuario);
        void cerrarSesion();
        void mostrarMenu();
        void mostrarInstrucciones();
        void iniciarJuego();
        void iniciarArcade();
        void continuarPartida();
        void mostrarNiveles();
        void mostrarRecords();
        void mostrarTienda();
        void mostrarAudio();
        void jugarNivel(int numeroNivel);

    private:
        void empezarPartida(int numeroNivel, int puntajeInicial);
        void revisarPartidaGuardada();

        PantallaLogin *pantallaLogin;
        MenuPrincipal *menuPrincipal;
        PantallaInstrucciones *pantallaInstrucciones;
        PantallaNiveles *pantallaNiveles;
        PantallaRecords *pantallaRecords;
        PantallaTienda *pantallaTienda;
        PantallaAudio *pantallaAudio;
        Juego *juego;
        VistaJuego *vistaJuego;
        GestorArchivos archivos;
};

#endif
