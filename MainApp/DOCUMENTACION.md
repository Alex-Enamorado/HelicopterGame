# HELICOPTER RESCUE — Documentación técnica (avance)

## Cómo abrirlo en Qt Creator

1. *File → Open File or Project…* → elegir `MainApp/CMakeLists.txt`.
2. Elegir el kit *Desktop Qt 6.x MinGW 64-bit* → *Configure Project*.
3. **Ctrl+R** para compilar y ejecutar.

Probado con Qt 6.12.0 y CMake. Las imágenes se toman de `../Recursos/HelicopterRescue`
por medio de `recursos.qrc` y quedan dentro del ejecutable.

## Archivos

| Archivo | Qué hace |
|---|---|
| `MainApp.cpp` | `main()`: crea la aplicación y la `VentanaPrincipal` |
| `VentanaPrincipal` | `QStackedWidget` de 1024×600 que cambia entre menú, instrucciones y juego |
| `MenuPrincipal` | Logo y botones PLAY, INSTRUCCIONES y EXIT. Emite una señal por botón |
| `PantallaInstrucciones` | Controles y objetivo del juego; botón MAIN MENU |
| `VistaJuego` | `QGraphicsView` que muestra la escena y le pasa las teclas al `Juego` |
| `Juego` | `QGraphicsScene` con el bucle principal (`QTimer`), estados, colisiones, rescate y niveles |
| `Helicoptero` | Física (gravedad, empuje, inercia, fricción), rotación, animaciones, golpes |
| `Animacion` | Arreglo fijo de frames (`QPixmap frames[8]`) y cuál mostrar según el tiempo |
| `Fondo` | Dos copias de la imagen del nivel que se desplazan juntas |
| `Obstaculo` | Torre o casa (estáticos) y dron (sube, baja y avanza hacia el jugador) |
| `GestorObstaculos` | Arreglo dinámico de punteros `Obstaculo**` |
| `Proyectil` / `ListaProyectiles` | Bala y lista enlazada simple de balas (`NodoProyectil`) |
| `Civil` / `ColaRescate` / `PuntoRescate` | Civil, cola FIFO de civiles (`NodoRescate`) y helipad |
| `PilaEventos` | Pila LIFO de la bitácora de eventos (`NodoEvento`) |
| `Hud` | Vidas, rescatados, nivel, tiempo y mensajes de fin de misión |
| `Nivel` | Datos de cada uno de los 3 niveles |
| `Sprites` | `cargarSprite()` (escala ×2 sin suavizar) y `crearBotonConImagen()` |
| `Constantes.h` | Medidas de la escena, vidas, cantidad de niveles, tolerancia de aterrizaje |

## Bucle del juego

`Juego::actualizarCuadro()` se llama cada ~16 ms con un `QTimer`. En cada cuadro:

1. Calcula `deltaTime` con `QElapsedTimer::nsecsElapsed()` (máximo 0.05 s).
2. Actualiza el helicóptero y revisa techo, suelo y helipad.
3. Si se pasó del límite de la cámara (x = 380), el mundo avanza esa distancia:
   se mueven fondo, obstáculos, balas y punto de rescate.
4. Genera obstáculos o un punto de rescate según la distancia recorrida.
5. Revisa colisiones, rescate y cronómetro, y actualiza el HUD.

## Física

En Qt el eje Y crece hacia abajo, así que la gravedad es positiva y el empuje se resta:

```
aceleracion = gravedad                (900)        sin ESPACIO
aceleracion = gravedad - empuje       (900 - 1800) con ESPACIO
aceleracion = gravedad + gravedad                  con FLECHA ABAJO

vy = vy + aceleracion * deltaTime     (limitada a ±450 px/s)
y  = y  + vy * deltaTime
```

* **Movimiento lateral:** con ← o → la `velocidadX` cambia `1500 * deltaTime` por cuadro
  (máximo ±350 px/s). Al soltar, la `friccion` (1200) la frena hasta 0.
* **Inclinación:** `anguloObjetivo = vy / 25`, máximo 18°;
  `rotacion += (anguloObjetivo - rotacion) * min(1, 5 * deltaTime)`.
* **Aterrizaje:** si toca el suelo o el helipad con `vy > 300 px/s` pierde una vida.

## Estructuras de datos (sin contenedores de la biblioteca estándar)

| Estructura | Clase | Uso |
|---|---|---|
| Arreglo dinámico de punteros | `GestorObstaculos` (`Obstaculo**`, 12 casillas) | `new` al crear, `delete` y `nullptr` al salir de pantalla |
| Cola FIFO | `ColaRescate` (`NodoRescate`) | Civiles esperando en el helipad; sube el del frente |
| Lista enlazada simple | `ListaProyectiles` (`NodoProyectil`) | Balas activas; se borran nodos del medio |
| Pila LIFO | `PilaEventos` (`NodoEvento`) | Bitácora; al final se muestran los últimos 5 eventos |

## Memoria

* Los widgets y la escena tienen un padre en Qt y se borran con él.
* El helicóptero, el fondo y los textos del HUD los borra la escena al destruirse.
* Obstáculos, balas, civiles, helipad y nodos se crean con `new` y los libera la clase que los
  maneja (`delete`). Borrar un `QGraphicsItem` lo saca de la escena automáticamente.
* Después de cada `delete` el puntero se deja en `nullptr`.
* `Juego::~Juego()` borra el punto de rescate; los destructores de `GestorObstaculos`,
  `ListaProyectiles`, `ColaRescate` y `PilaEventos` vacían sus estructuras.

## Pruebas realizadas

| Prueba | Resultado |
|---|---|
| Menú, instrucciones, EXIT y MAIN MENU | Correcto |
| Vuelo, techo bajo el HUD y aterrizaje suave | Correcto |
| El fondo se desplaza al avanzar | Correcto |
| Aparecen y desaparecen obstáculos | Correcto |
| Choque con obstáculos: pierde vida, queda invulnerable 1.5 s | Correcto |
| Aterrizaje brusco: pierde vida | Correcto |
| 0 vidas: animación de choque y GAME OVER | Correcto |
| Tiempo en 00:00: GAME OVER "Se acabo el tiempo" | Correcto |
| Aterrizar en el helipad: suben los civiles en orden (FIFO) | Correcto |
| Disparo: las balas destruyen drones ("Dron destruido" en la bitácora) | Correcto |
| Bitácora: los eventos salen del más reciente al más viejo | Correcto |
| Completar nivel 1 → nivel 2 → nivel 3 → volver al 1 | Correcto |
| ENTER reintenta, ESC vuelve al menú | Correcto |
