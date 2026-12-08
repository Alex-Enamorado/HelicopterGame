# Helicopter Rescue

Proyecto final de **Programación 3 (CCC208)** — UNITEC, MSc. Idiáquez G.
Integrantes: **Alex Enamorado** y **Oscar Canahuati**.

Juego 2D en C++ con Qt (QGraphicsScene / QGraphicsView). El jugador controla el empuje
de un helicóptero de rescate, esquiva obstáculos, misiles y artillería, derriba enemigos,
recoge en el aire bidones de combustible, cajas de balas y monedas, y aterriza en los helipads
para que suban los civiles antes de que se acabe el tiempo. Con las monedas se gira una ruleta
(botón SHOP) que regala skins para el helicóptero.

> Estado: **juego completo**. La lista de lo hecho está en [`AVANCE.md`](AVANCE.md).

## Descargar y jugar (Windows)

En la sección **Releases** del repositorio está el archivo `HelicopterRescue_Windows.zip`.
Se descomprime en cualquier carpeta y se abre `HelicopterRescue.exe`. No necesita instalar
nada: la carpeta ya trae las DLL de Qt (se preparó con `windeployqt`).

Los récords, los mejores tiempos, la partida guardada, las monedas y las skins se escriben en
`%APPDATA%\HelicopterRescue\` (archivos de texto).

## Requisitos para compilar

- Qt 6 con los módulos **Widgets** y **Multimedia** (probado con **Qt 6.12.0, kit MinGW 64-bit**).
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

### Carpeta para distribuir

`Herramientas/empaquetar.ps1` compila en Release, copia las DLL con `windeployqt` y arma
`dist/HelicopterRescue_Windows.zip`:

```powershell
powershell -ExecutionPolicy Bypass -File Herramientas\empaquetar.ps1
```

Las imágenes (`Recursos/HelicopterRescue/`) y los sonidos (`Recursos/Sonidos/`) se cargan por
medio de `MainApp/recursos.qrc` y quedan incrustados dentro del ejecutable.

## Controles

| Tecla | Acción |
|---|---|
| ESPACIO o ↑ | Subir (empuje del rotor) |
| ↓ | Bajar más rápido |
| ← / → | Moverse hacia atrás / avanzar (al avanzar se desplaza el escenario) |
| X | Disparar (cada disparo gasta una bala) |
| P | Pausa |
| M / N | Apagar o prender la música / los efectos de sonido |
| ENTER | Al terminar: siguiente nivel o reintentar |
| ESC | Volver al menú |

## Qué hay implementado

- Menú con nombre del piloto y los botones del pack: PLAY, CONTINUE (partida guardada), LEVELS,
  RECORDS, INSTRUCTIONS, SHOP y EXIT, todo en una sola ventana (`QStackedWidget`).
- Física del helicóptero: gravedad, empuje, inercia, fricción lateral, rotación suave y viento.
- Fondo que se desplaza (una sola imagen, sin parallax) y obstáculos propios de cada escenario.
- Obstáculos en un **arreglo dinámico de punteros** (`Obstaculo**`): torres y casas (estáticos),
  drones y helicópteros enemigos (dinámicos, disparan) y ráfagas de artillería. Se crean con
  `new` y se liberan con `delete` al salir de la pantalla.
- Efectos visuales (explosiones, humo, polvo, brillo y corrientes de viento) en otro arreglo de
  punteros (`Efecto**`).
- **Viento**: panel WIND del pack con una flecha animada en 8 direcciones y barras de fuerza
  (0 a 3); cuando hay viento horizontal cruzan corrientes de aire por la pantalla.
- Colisiones con la forma real de los sprites, 3 vidas e invulnerabilidad después de un golpe.
- Tolerancia de velocidad al aterrizar (en el nivel 3, tolerancia cero).
- Rescate: helipad con civiles en una **cola FIFO** (`NodoRescate`).
- Disparo con una **lista enlazada** de proyectiles (`NodoProyectil`); las balas enemigas usan otra.
- Oleadas de misiles en una **cola FIFO** (`NodoMisil`).
- Bitácora de eventos con una **pila** (`NodoEvento`), mostrada al terminar la misión.
- **Hilo secundario con `QThread`** (`CalculadorAmbiente`): calcula el viento, las turbulencias
  y la puntería de la artillería, y se comunica con el juego solo por señales y slots.
- **Recolectables en el aire** en otro arreglo de punteros (`Recolectable**`): bidones de
  combustible (niveles 2 y 3, +35 %), cajas de balas (+15; se empieza con 30 y cada disparo gasta
  una) y monedas, que sueltan los drones (2) y helicópteros enemigos (3) al ser derribados.
- **Ruleta de skins** (botón SHOP): cada giro cuesta 10 monedas y da una de las 6 skins del pack
  (desierto, ártico, marina, rescate civil, nocturno y espacial). La rueda se dibuja con `QPainter`
  y gira con desaceleración constante; si sale una skin repetida se devuelven 5 monedas. Tiene
  además un sector con una skin secreta, toda en negro, que nunca sale: si la rueda va a frenar
  ahí, sigue despacio hasta el sector siguiente (por eso ESPACIAL sale el doble). Las monedas y
  las skins ganadas se guardan en `skins.txt`.
- Puntaje, top 10 de récords (ordenamiento por inserción y búsqueda lineal hechos a mano),
  mejor tiempo por nivel y partida guardada en **archivos de texto con `fstream`**.
- Pausa (P y automática al perder el foco), sonido y música (`QSoundEffect`, `QMediaPlayer`).
- 3 niveles (5, 10 y 15 civiles) con escenario, tiempo, viento y enemigos distintos.

## Niveles

| Nivel | Escenario | Civiles | Tiempo | Reglas |
|---|---|---|---|---|
| 1 | Zona Urbana Sitiada (ciudad) | 5 | 2:00 | Viento en calma, fuego leve |
| 2 | Valle de Conflicto (selva) | 10 | 2:50 | Viento constante, combustible (bidones en el aire), misiles |
| 3 | Base Enemiga bajo Tormenta (nieve) | 15 | 3:20 | Turbulencias, artillería, más misiles, tolerancia cero |

## Estructura

```
HelicopterGame/
├── MainApp/                    código fuente (.h y .cpp), CMakeLists.txt y recursos.qrc
├── Recursos/HelicopterRescue/  sprites y fondos de pixel art que usa el juego
├── Recursos/Sonidos/           efectos y música (.wav generados con Herramientas/generar_sonidos.js)
├── Herramientas/               scripts: generar sonidos y empaquetar la versión para Windows
├── Documentos/                 manuales, informe final, presentación, diagramas, fuentes y capturas
├── Informe_Avance_Helicopter_Rescue.docx   informe de la fase de avance (60 %)
├── AVANCE.md                   lo hecho, por fase
└── README.md
```

Los archivos `Recursos/00_...` a `Recursos/27_...` son los recursos de la primera versión y
ya no los usa el código.

## Diagrama de clases

Versión completa: `Documentos/Diagrama_de_Clases.png`.

```mermaid
classDiagram
    direction LR
    QStackedWidget <|-- VentanaPrincipal
    QWidget <|-- MenuPrincipal
    QWidget <|-- PantallaInstrucciones
    QWidget <|-- PantallaNiveles
    QWidget <|-- PantallaRecords
    QWidget <|-- PantallaRuleta
    QWidget <|-- Ruleta
    QGraphicsView <|-- VistaJuego
    QGraphicsScene <|-- Juego
    QObject <|-- CalculadorAmbiente
    QGraphicsPixmapItem <|-- Helicoptero
    QGraphicsPixmapItem <|-- Obstaculo
    QGraphicsPixmapItem <|-- Proyectil
    QGraphicsPixmapItem <|-- Civil
    QGraphicsPixmapItem <|-- Misil
    QGraphicsPixmapItem <|-- Efecto
    QGraphicsPixmapItem <|-- Recolectable

    VentanaPrincipal *-- MenuPrincipal
    VentanaPrincipal *-- PantallaInstrucciones
    VentanaPrincipal *-- PantallaNiveles
    VentanaPrincipal *-- PantallaRecords
    VentanaPrincipal *-- PantallaRuleta
    PantallaRuleta *-- Ruleta
    VentanaPrincipal *-- Juego
    VentanaPrincipal *-- VistaJuego
    VistaJuego --> Juego : teclas

    Juego *-- Nivel
    Juego *-- Fondo
    Juego *-- Hud
    Juego *-- GestorObstaculos
    Juego *-- GestorEfectos
    Juego *-- GestorRecolectables
    Juego *-- ListaProyectiles
    Juego *-- ColaMisiles
    Juego *-- PilaEventos
    Juego *-- GestorArchivos
    Juego *-- Sonidos
    Juego o-- Helicoptero
    Juego *-- PuntoRescate
    Juego ..> CalculadorAmbiente : señales (QThread)

    GestorObstaculos *-- Obstaculo : Obstaculo**
    GestorEfectos *-- Efecto : Efecto**
    GestorRecolectables *-- Recolectable : Recolectable**
    ListaProyectiles *-- NodoProyectil
    NodoProyectil --> Proyectil
    ColaMisiles *-- NodoMisil
    NodoMisil --> Misil
    PuntoRescate *-- ColaRescate
    ColaRescate *-- NodoRescate
    NodoRescate --> Civil
    PilaEventos *-- NodoEvento
```

## Documentos

| Documento | Ubicación |
|---|---|
| Informe final | `Documentos/Informe_Final_Helicopter_Rescue.docx` |
| Informe de avance | `Informe_Avance_Helicopter_Rescue.docx` |
| Manual de usuario | `Documentos/Manual_de_Usuario.docx` |
| Manual técnico | `Documentos/Manual_Tecnico.docx` |
| Presentación para la defensa | `Documentos/Presentacion_Defensa.pptx` |
| Diagrama de clases | `Documentos/Diagrama_de_Clases.png` |
| Fuentes de investigación | `Documentos/Fuentes_de_Investigacion.docx` |
| Capturas del juego | `Documentos/capturas/` |
