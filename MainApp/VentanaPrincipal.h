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
#include "PantallaHistoria.h"
#include "Juego.h"
#include "VistaJuego.h"
#include "GestorArchivos.h"

// ventana principal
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
        void terminarHistoria();

    private:
        void empezarPartida(int numeroNivel, int puntajeInicial);
        void abrirJuego(int numeroNivel, int puntajeInicial);
        void revisarPartidaGuardada();

        PantallaLogin *pantallaLogin;
        MenuPrincipal *menuPrincipal;
        PantallaInstrucciones *pantallaInstrucciones;
        PantallaNiveles *pantallaNiveles;
        PantallaRecords *pantallaRecords;
        PantallaTienda *pantallaTienda;
        PantallaAudio *pantallaAudio;
        PantallaHistoria *pantallaHistoria;
        Juego *juego;
        VistaJuego *vistaJuego;
        GestorArchivos archivos;
        int puntajeDespuesDeHistoria = 0;   // puntaje guardado
};

#endif
