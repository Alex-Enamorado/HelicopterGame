# Helicopter Rescue

Proyecto final de **Programación 3 (CCC208)** — UNITEC, MSc. Idiáquez G.
Integrantes: **Alex Enamorado** y **Oscar Canahuati**.

Juego 2D en C++ con Qt (QGraphicsScene / QGraphicsView). El jugador controla el empuje
de un helicóptero de rescate, esquiva obstáculos, dispara a drones y aterriza en los
helipads para que suban los civiles antes de que se acabe el tiempo.

> Estado actual: **avance de aproximadamente 60 %**. La lista de lo hecho y lo que falta
> está en [`AVANCE.md`](AVANCE.md).

## Requisitos

- Qt 6 con el módulo **Widgets** (probado con **Qt 6.12.0, kit MinGW 64-bit**).
- CMake 3.16 o superior (viene con Qt en `C:\Qt\Tools\CMake_64`).
- Qt Creator (opcional, recomendado).

El `CMakeLists.txt` también busca Qt 5, pero el proyecto solo se probó con Qt 6.12.

## Compilar y ejecutar

### Opción 1: Qt Creator

1. *File → Open File or Project…* y elegir `MainApp/CMakeLists.txt`.
2. Escoger el kit **Desktop Qt 6.x MinGW 64-bit** y presionar *Configure Project*.
3. **Ctrl+R** para compilar y ejecutar.

### Opción 2: línea de comandos (PowerShell)

Desde la carpeta raíz del repositorio, con las rutas por defecto del instalador de Qt:

```powershell
$env:PATH = "C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\CMake_64\bin;C:\Qt\Tools\Ninja;C:\Qt\6.12.0\mingw_64\bin;" + $env:PATH
cmake -S MainApp -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:/Qt/6.12.0/mingw_64
cmake --build build
.\build\HelicopterRescue.exe
```

Para ejecutar el `.exe` fuera de esa consola hay que copiar las DLL de Qt junto a él, por
ejemplo con `windeployqt build\HelicopterRescue.exe`.

Las imágenes se cargan desde `Recursos/HelicopterRescue/` por medio de `MainApp/recursos.qrc`
y quedan incrustadas dentro del ejecutable.

## Controles

| Tecla | Acción |
|---|---|
| ESPACIO o ↑ | Subir (empuje del rotor) |
| ↓ | Bajar más rápido |
| ← / → | Moverse hacia atrás / avanzar (al avanzar se desplaza el escenario) |
| X | Disparar |
| ENTER | Al terminar: siguiente nivel o reintentar |
| ESC | Volver al menú |

## Qué hay implementado

- Menú principal, pantalla de instrucciones y cambio de pantallas en una sola ventana.
- Física del helicóptero: gravedad, empuje, inercia, fricción lateral y rotación suave.
- Fondo que se desplaza cuando el helicóptero avanza (una sola imagen, sin parallax).
- Obstáculos en un **arreglo dinámico de punteros** (`Obstaculo**`): torres y casas (estáticos)
  y drones (dinámicos). Se crean con `new` al entrar y se liberan con `delete` al salir.
- Colisiones con la forma real de los sprites, 3 vidas e invulnerabilidad después de un golpe.
- Tolerancia de velocidad al aterrizar (un aterrizaje brusco quita una vida).
- Rescate: helipad con civiles guardados en una **cola FIFO** (`NodoRescate`).
- Disparo con una **lista enlazada** de proyectiles (`NodoProyectil`).
- Bitácora de eventos con una **pila** (`NodoEvento`), mostrada al terminar la misión.
- HUD con vidas, rescatados, nivel y cronómetro con límite de tiempo.
- 3 niveles (5, 10 y 15 civiles) con fondo, tiempo y dificultad distintos.

## Estructura

```
HelicopterGame/
├── MainApp/                 código fuente (.h y .cpp), CMakeLists.txt y recursos.qrc
├── Recursos/HelicopterRescue/  sprites y fondos de pixel art que usa el juego
├── Documentos/              manuales, diagrama de clases, fuentes y capturas
├── Informe_Avance_Helicopter_Rescue.docx
├── AVANCE.md                lo hecho y lo que falta
└── README.md
```

Los archivos `Recursos/00_...` a `Recursos/27_...` son los recursos de la primera versión y
ya no los usa el código.

## Diagrama de clases

```mermaid
classDiagram
    direction LR
    QStackedWidget <|-- VentanaPrincipal
    QWidget <|-- MenuPrincipal
    QWidget <|-- PantallaInstrucciones
    QGraphicsView <|-- VistaJuego
    QGraphicsScene <|-- Juego
    QGraphicsPixmapItem <|-- Helicoptero
    QGraphicsPixmapItem <|-- Obstaculo
    QGraphicsPixmapItem <|-- Proyectil
    QGraphicsPixmapItem <|-- Civil

    VentanaPrincipal *-- MenuPrincipal
    VentanaPrincipal *-- PantallaInstrucciones
    VentanaPrincipal *-- Juego
    VentanaPrincipal *-- VistaJuego
    VistaJuego --> Juego : teclas

    Juego *-- Nivel
    Juego *-- Fondo
    Juego *-- Hud
    Juego *-- GestorObstaculos
    Juego *-- ListaProyectiles
    Juego *-- PilaEventos
    Juego o-- Helicoptero
    Juego *-- PuntoRescate

    GestorObstaculos *-- Obstaculo : Obstaculo**
    ListaProyectiles *-- NodoProyectil
    NodoProyectil --> Proyectil
    PuntoRescate *-- ColaRescate
    ColaRescate *-- NodoRescate
    NodoRescate --> Civil
    PilaEventos *-- NodoEvento
    Helicoptero *-- Animacion
    Obstaculo *-- Animacion
    Proyectil *-- Animacion
    Civil *-- Animacion
```

## Documentos

| Documento | Ubicación |
|---|---|
| Informe de avance | `Informe_Avance_Helicopter_Rescue.docx` |
| Manual de usuario | `Documentos/Manual_de_Usuario.docx` |
| Manual técnico | `Documentos/Manual_Tecnico.docx` |
| Diagrama de clases | `Documentos/Diagrama_de_Clases.png` |
| Fuentes de investigación | `Documentos/Fuentes_de_Investigacion.docx` |
| Capturas del juego | `Documentos/capturas/` |
