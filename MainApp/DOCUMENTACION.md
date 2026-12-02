# HELICOPTER RESCUE — Documentación técnica (versión final)

La explicación completa de cada clase está en `Documentos/Manual_Tecnico.docx`. Este archivo es un
resumen para leer junto al código.

## Cómo abrirlo en Qt Creator

1. *File → Open File or Project…* → elegir `MainApp/CMakeLists.txt`.
2. Elegir el kit *Desktop Qt 6.x MinGW 64-bit* → *Configure Project*.
3. **Ctrl+R** para compilar y ejecutar.

Probado con Qt 6.12.0 (módulos Widgets y Multimedia) y CMake. Las imágenes (`../Recursos/HelicopterRescue`)
y los sonidos (`../Recursos/Sonidos`) se declaran en `recursos.qrc` y quedan dentro del ejecutable.

## Archivos

| Archivo | Qué hace |
|---|---|
| `MainApp.cpp` | `main()`: crea la aplicación y la `VentanaPrincipal` |
| `VentanaPrincipal` | `QStackedWidget` de 1024×600 que cambia entre menú, instrucciones, niveles, récords y juego |
| `MenuPrincipal` | Nombre del piloto y botones PLAY, CONTINUE, LEVELS, RECORDS, INSTRUCTIONS y EXIT (imágenes del pack) |
| `PantallaInstrucciones` | Controles, objetivo y reglas de cada nivel |
| `PantallaNiveles` | Selección de niveles; los no ganados aparecen bloqueados |
| `PantallaRecords` | Top 10, mejores tiempos y buscador de pilotos |
| `VistaJuego` | `QGraphicsView` que muestra la escena y le pasa las teclas al `Juego` |
| `Juego` | `QGraphicsScene` con el bucle principal (`QTimer`), estados, reglas y el hilo secundario |
| `CalculadorAmbiente` | Trabajador del hilo secundario (`QThread`): viento, turbulencias y artillería |
| `Helicoptero` | Física (gravedad, empuje, inercia, fricción, viento), rotación, animaciones, golpes, combustible |
| `Animacion` | Arreglo fijo de frames (`QPixmap frames[8]`); puede reflejarlos |
| `Fondo` | Dos copias de la imagen del nivel que se desplazan juntas |
| `Obstaculo` | Torre o casa (según el escenario), dron, helicóptero enemigo o ráfaga de artillería |
| `GestorObstaculos` / `GestorEfectos` | Arreglos dinámicos de punteros `Obstaculo**` (12) y `Efecto**` (24) |
| `Efecto` | Explosión, humo, polvo o brillo que se ve una vez |
| `Proyectil` / `ListaProyectiles` | Bala del jugador o enemiga y lista enlazada simple (`NodoProyectil`) |
| `Misil` / `ColaMisiles` | Misil enemigo y cola FIFO de las oleadas (`NodoMisil`) |
| `Civil` / `ColaRescate` / `PuntoRescate` | Civil, cola FIFO (`NodoRescate`) y helipad |
| `PuntoRepostaje` | Plataforma con tanques de combustible |
| `PilaEventos` | Pila LIFO de la bitácora (`NodoEvento`) |
| `GestorArchivos` | Archivos de texto con `fstream`, ordenamiento por inserción y búsqueda lineal |
| `Hud` | Vidas, rescatados, puntaje, nivel, combustible, tiempo, viento, avisos y mensajes |
| `Nivel` | Datos y reglas de cada uno de los 3 niveles |
| `Sonidos` | Efectos (`QSoundEffect`) y música (`QMediaPlayer`) |
| `Sprites` | `cargarSprite()` (escala sin suavizar) y `crearBotonConImagen()` |
| `Constantes.h` | Medidas de la escena, vidas, niveles, récords y tolerancia de aterrizaje |

## Bucle del juego

`Juego::actualizarCuadro()` se llama cada ~16 ms con un `QTimer` (en pausa el timer está detenido):

1. Calcula el tiempo transcurrido con `QElapsedTimer::nsecsElapsed()` (máximo 0.05 s).
2. Actualiza el helicóptero y revisa techo, suelo, helipad o plataforma (tolerancia de aterrizaje).
3. Si la partida terminó, solo terminan las explosiones.
4. Mueve el mundo (cámara en x = 380): fondo, obstáculos, balas, misiles, puntos de rescate y repostaje.
5. Disparos enemigos, oleadas de misiles, impactos y `procesarDerribos()` (explosiones, puntos y bitácora).
6. Genera obstáculos, helipads o plataformas según la distancia recorrida.
7. Revisa colisiones, rescate, combustible y cronómetro; manda la posición del helicóptero al hilo
   (radar) y actualiza el HUD.

## Hilo secundario

`CalculadorAmbiente` (QObject) se crea con `new`, se mueve a `hiloAmbiente` (QThread) con `moveToThread`
y empieza con la señal `started()`; su QTimer de 50 ms se crea dentro del hilo. Recibe los datos del nivel
y el radar por slots y devuelve `vientoCalculado` y `disparoArtilleria` por señales (conexiones encoladas).
No comparte variables con el hilo principal. Al destruir `Juego` se llama `quit()` y `wait()`.

## Física

```
aceleracionY = gravedad + vientoY (- empuje con ESPACIO y combustible) (+ gravedad con FLECHA ABAJO)
vy = vy + aceleracionY * dt          (limitada a ±450 px/s)
y  = y + vy * dt
x  = x + (vx + vientoX) * dt         (vientoX = 0 si está apoyado)
angulo = vy / 25 (máx. 18°), rotacion += (angulo - rotacion) * min(1, 5 * dt)
```

Aterrizar a más de 300 px/s quita una vida (en el nivel 3, tolerancia cero: destruye el helicóptero).

## Estructuras de datos (sin contenedores de la biblioteca estándar)

| Estructura | Clase | Uso |
|---|---|---|
| Arreglo dinámico de punteros | `GestorObstaculos` (`Obstaculo**`), `GestorEfectos` (`Efecto**`) | `new` al crear, `delete` y `nullptr` al salir o terminar |
| Cola FIFO | `ColaRescate` (`NodoRescate`), `ColaMisiles` (`NodoMisil`) | Civiles en el helipad; oleadas de misiles (salen solo por el frente) |
| Lista enlazada simple | `ListaProyectiles` (`NodoProyectil`) | Balas del jugador y balas enemigas |
| Pila LIFO | `PilaEventos` (`NodoEvento`) | Bitácora; al final se muestran los últimos 5 eventos |

## Archivos de datos

En `%APPDATA%\HelicopterRescue`: `records.txt` (nombre;puntaje;nivel), `tiempos.txt` (nivel;nombre;segundos),
`partida.txt` (nombre;nivel;puntaje), `progreso.txt` (nivel desbloqueado) y `jugador.txt` (último nombre).

## Memoria

* Los widgets, la escena y sus items los borra Qt (padre o escena).
* Obstáculos, efectos, balas, misiles, civiles, helipads, plataformas y nodos se crean con `new` y los
  libera la clase que los maneja. Borrar un `QGraphicsItem` lo saca de la escena.
* Después de cada `delete` el puntero queda en `nullptr`.
* Prueba: 95 s de juego con reintentos, memoria estable entre 55 y 58 MB.

## Pruebas realizadas (versión final)

| Prueba | Resultado |
|---|---|
| Menú, nombre del piloto, LEVELS, RECORDS, INSTRUCTIONS | Correcto |
| Nivel 1 completo con piloto automático (5 civiles en 25 s) | Correcto |
| Nivel 2: viento, combustible, repostaje (un evento por visita), misiles | Correcto |
| Nivel 3: turbulencias, artillería, helicóptero enemigo, tolerancia cero | Correcto |
| Récords con renglones dañados en el archivo | Se ignoran |
| Pausa (P), música (M), salida con el hilo activo (código 0) | Correcto |
| Versión portable (.zip) sin Qt en el PATH | Correcto |
