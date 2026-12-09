cmake_minimum_required(VERSION 3.16)

project(HelicopterRescue LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Multimedia)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Multimedia)

add_executable(HelicopterRescue WIN32
    recursos.qrc
    MainApp.cpp
    Helicoptero.h helicoptero.cpp
    PantallaLogin.h PantallaLogin.cpp
    MenuPrincipal.h MenuPrincipal.cpp
    VentanaPrincipal.h VentanaPrincipal.cpp
    VistaJuego.h VistaJuego.cpp
    Juego.h Juego.cpp
    Sprites.h Sprites.cpp
    PantallaInstrucciones.h PantallaInstrucciones.cpp
    Animacion.h Animacion.cpp
    Constantes.h
    Fondo.h Fondo.cpp
    Obstaculo.h Obstaculo.cpp
    GestorObstaculos.h GestorObstaculos.cpp
    Hud.h Hud.cpp
    Civil.h Civil.cpp
    ColaRescate.h ColaRescate.cpp
    PuntoRescate.h PuntoRescate.cpp
    Proyectil.h Proyectil.cpp
    ListaProyectiles.h ListaProyectiles.cpp
    PilaEventos.h PilaEventos.cpp
    Nivel.h Nivel.cpp
    Efecto.h Efecto.cpp
    GestorEfectos.h GestorEfectos.cpp
    CalculadorAmbiente.h CalculadorAmbiente.cpp
    Misil.h Misil.cpp
    ColaMisiles.h ColaMisiles.cpp
    Recolectable.h Recolectable.cpp
    GestorRecolectables.h GestorRecolectables.cpp
    GestorArchivos.h GestorArchivos.cpp
    PantallaNiveles.h PantallaNiveles.cpp
    PantallaRecords.h PantallaRecords.cpp
    PantallaTienda.h PantallaTienda.cpp
    PantallaAudio.h PantallaAudio.cpp
    PantallaHistoria.h PantallaHistoria.cpp
    Sonidos.h Sonidos.cpp
    Escudo.h Escudo.cpp
)

target_link_libraries(HelicopterRescue PRIVATE Qt${QT_VERSION_MAJOR}::Widgets Qt${QT_VERSION_MAJOR}::Multimedia)
