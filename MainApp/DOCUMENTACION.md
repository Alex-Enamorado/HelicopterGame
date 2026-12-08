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
| `VentanaPrincipal` | `QStackedWidget` de 1024×600 que cambia entre menú, instrucciones, niveles, récords, SHOP y juego |
| `MenuPrincipal` | Nombre del piloto y botones PLAY, CONTINUE, ARCADE, LEVELS, RECORDS, SHOP, INSTRUCTIONS y EXIT (imágenes del pack; ARCADE armado con sus letras); SHOP abre la tienda de skins y ARCADE el modo infinito |
| `PantallaInstrucciones` | Controles, objetivo y reglas de cada nivel |
| `PantallaNiveles` | Selección de niveles; los no ganados aparecen bloqueados |
| `PantallaRecords` | Top 10, mejores tiempos y buscador de pilotos |
| `PantallaTienda` | SHOP: al tocar una skin la muestra en grande con su precio; un botón la compra con monedas, la pone (USAR) o dice EN USO; la secreta aparece como «???» en negro y no se puede comprar |
| `VistaJuego` | `QGraphicsView` que muestra la escena y le pasa las teclas al `Juego` |
| `Juego` | `QGraphicsScene` con el bucle principal (`QTimer`), estados, reglas y el hilo secundario |
| `CalculadorAmbiente` | Trabajador del hilo secundario (`QThread`): viento, turbulencias y artillería |
| `Helicoptero` | Física (gravedad, empuje, inercia, fricción, viento), rotación, animaciones, golpes, combustible y skin (`cargarSkin`) |
| `Animacion` | Arreglo fijo de frames (`QPixmap frames[8]`); puede reflejarlos |
| `Fondo` | Dos copias de la imagen del nivel que se desplazan juntas |
| `Obstaculo` | Torre o casa (según el escenario), dron, helicóptero enemigo o ráfaga de artillería (una granada que sube desde el suelo con una estela de humo y explota al llegar) |
| `GestorObstaculos` / `GestorEfectos` / `GestorRecolectables` | Arreglos dinámicos de punteros `Obstaculo**` (12), `Efecto**` (24) y `Recolectable**` (16) |
| `Efecto` | Explosión, humo, polvo, brillo o corriente de viento que se ve una vez |
| `Recolectable` | Bidón de combustible, caja de balas o moneda que flota en el aire y se recoge al tocarlo |
| `Proyectil` / `ListaProyectiles` | Bala del jugador o enemiga y lista enlazada simple (`NodoProyectil`) |
| `Misil` / `ColaMisiles` | Misil enemigo y cola FIFO de las oleadas (`NodoMisil`) |
| `Civil` / `ColaRescate` / `PuntoRescate` | Civil, cola FIFO (`NodoRescate`) y helipad |
| `PilaEventos` | Pila LIFO de la bitácora (`NodoEvento`) |
| `GestorArchivos` | Archivos de texto con `fstream`, ordenamiento por inserción, búsqueda lineal y `struct Garaje` (monedas y skins) y `struct ResultadoArcade` (mejor partida del arcade) |
| `Hud` | Vidas, rescatados, puntaje, nivel o etapa del arcade, combustible, tiempo (en el arcade cuenta hacia arriba), panel WIND (fuerza 0 a 3 y anemómetro que gira según la fuerza) y rosa de los vientos (aguja en 8 direcciones), balas, monedas, avisos y mensajes |
| `Nivel` | Datos y reglas de cada uno de los 3 niveles; `cargarArcade(int)` arma una etapa del modo arcade (zona que toca y dificultad de la vuelta) |
| `Sonidos` | Efectos (`QSoundEffect`) y música (`QMediaPlayer`) |
| `Sprites` | `cargarSprite()` (escala sin suavizar), `crearSilueta()` (recorre los píxeles con dos `for` y los pinta de un color: negro para la skin secreta, rojo para los contornos), `crearContorno()` y `crearItemContorno()` (contorno rojo de lo que choca, como item hijo detrás del objeto) y `crearBotonConImagen()` |
| `Constantes.h` | Medidas de la escena, vidas, niveles, récords, tolerancia de aterrizaje, munición, skins y precio de cada skin |

## Bucle del juego

`Juego::actualizarCuadro()` se llama cada ~16 ms con un `QTimer` (en pausa el timer está detenido):

1. Calcula el tiempo transcurrido con `QElapsedTimer::nsecsElapsed()` (máximo 0.05 s).
2. Actualiza el helicóptero y revisa techo, suelo o helipad (tolerancia de aterrizaje).
3. Si la partida terminó, solo terminan las explosiones.
4. Mueve el mundo (cámara en x = 380): fondo, obstáculos, recolectables, balas, misiles y puntos de rescate.
5. Disparos enemigos, oleadas de misiles, impactos y `procesarDerribos()` (explosiones, puntos, bitácora y monedas).
6. Genera obstáculos, helipads y recolectables (bidones y cajas de balas) según la distancia recorrida.
7. Revisa colisiones, recolectables que toca el helicóptero, rescate, combustible, corrientes de viento y cronómetro; manda la posición del helicóptero al hilo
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

Aterrizar a más de 400 px/s quita una vida (en el nivel 3, tolerancia cero: destruye el helicóptero); chocar con el techo a más de 300 px/s, también.

## Estructuras de datos (sin contenedores de la biblioteca estándar)

| Estructura | Clase | Uso |
|---|---|---|
| Arreglo dinámico de punteros | `GestorObstaculos` (`Obstaculo**`), `GestorEfectos` (`Efecto**`), `GestorRecolectables` (`Recolectable**`) | `new` al crear, `delete` y `nullptr` al salir, terminar o recogerse |
| Cola FIFO | `ColaRescate` (`NodoRescate`), `ColaMisiles` (`NodoMisil`) | Civiles en el helipad; oleadas de misiles (salen solo por el frente) |
| Lista enlazada simple | `ListaProyectiles` (`NodoProyectil`) | Balas del jugador y balas enemigas |
| Pila LIFO | `PilaEventos` (`NodoEvento`) | Bitácora; al final se muestran los últimos 5 eventos |

## Archivos de datos

En `%APPDATA%\HelicopterRescue`: `records.txt` (nombre;puntaje;nivel), `tiempos.txt` (nivel;nombre;segundos),
`partida.txt` (nombre;nivel;puntaje), `progreso.txt` (nivel desbloqueado), `jugador.txt` (último nombre)
y `skins.txt` (tres renglones: monedas, skin en uso y un 1 o 0 por cada skin ganada, por ejemplo `1001000`)
y `arcade.txt` (nombre;puntaje;segundos;etapa: la mejor partida del modo arcade; solo se reemplaza con un puntaje mayor).
Las monedas se suman al archivo al ganar, al perder, al volver al menú y al cerrar la ventana.

## Código simple

El código está escrito para poder explicarlo línea por línea: sin lambdas, ternarios, `auto`, templates ni punteros
inteligentes; las funciones largas están divididas en partes con nombre (por ejemplo `actualizarCuadro()` llama a
`calcularTiempoDelCuadro()`, `moverMundo()`, `revisarReglas()`, `actualizarTiempoLimite()` y `actualizarHud()`), las
condiciones largas están separadas en varios `if` y las fórmulas se guardan en variables (`nuevaX`, `nuevaY`) antes
de usarlas. Los archivos se leen con `getline` y cada campo se separa con `QString::section` y se convierte con `toInt`.

## Memoria

* Los widgets, la escena y sus items los borra Qt (padre o escena).
* Obstáculos, efectos, recolectables, balas, misiles, civiles, helipads y nodos se crean con `new` y los
  libera la clase que los maneja. Borrar un `QGraphicsItem` lo saca de la escena.
* Después de cada `delete` el puntero queda en `nullptr`.
* Prueba: 95 s de juego con reintentos, memoria estable entre 55 y 58 MB.

## Pruebas realizadas (versión final)

| Prueba | Resultado |
|---|---|
| Menú, nombre del piloto, LEVELS, RECORDS, INSTRUCTIONS | Correcto |
| Nivel 1 completo con piloto automático (5 civiles en 25 s) | Correcto |
| Nivel 2: viento, combustible, bidones en el aire (suben el tanque y se anotan en la bitácora), misiles | Correcto |
| Cajas de balas: +15 al recogerlas, -1 por disparo, aviso SIN BALAS en 0 | Correcto |
| Monedas al derribar drones y helicópteros; se guardan en `skins.txt` | Correcto |
| SHOP: no compra si faltan monedas, cobra el precio exacto, la skin comprada queda puesta y USAR cambia de skin | Correcto |
| Skin secreta: su botón está deshabilitado y en negro, no se puede comprar ni usar | Correcto |
| Panel WIND: la aguja de la rosa, la fuerza y el anemómetro cambian con las ráfagas del nivel 3; calma en el nivel 1 | Correcto |
| La skin elegida se ve en el helicóptero al empezar el nivel | Correcto |
| Nivel 3: turbulencias, artillería, helicóptero enemigo, tolerancia cero | Correcto |
| Techo: chocar subiendo a más de 300 px/s quita una vida (una sola si se queda pegado); subiendo despacio no; en el nivel 3 la artillería no se pega al techo | Correcto |
| Contorno rojo en obstáculos, drones, helicópteros enemigos, misiles y balas enemigas; no en el fondo ni en las balas del jugador | Correcto |
| Arcade: una etapa nueva cada minuto (+250), las zonas se repiten y la etapa 4 vuelve a la ciudad; con etapas de 3 s se llegó a la etapa 32 | Correcto |
| Arcade: GAME OVER con el tiempo y la etapa, `arcade.txt` con la mejor partida, ENTER vuelve a la etapa 1, MEJOR ARCADE en RECORDS | Correcto |
| `arcade.txt` dañado (letras, negativos, etapa 0, campos de menos) | Se ignora |
| Récords con renglones dañados en el archivo | Se ignoran |
| Pausa (P), música (M), salida con el hilo activo (código 0) | Correcto |
| Versión portable (.zip) sin Qt en el PATH | Correcto |
