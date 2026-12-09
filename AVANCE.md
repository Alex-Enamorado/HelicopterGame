# Avance del proyecto — Helicopter Rescue

Proyecto final de Programación 3 (CCC208) · Alex Enamorado y Oscar Canahuati

- **Entrega:** 8 de diciembre (carpeta `Proyecto_Programacion3_C++` con instalador)
- **Defensa:** a partir del 9 de diciembre
- **Fase de avance:** cerca del 60% del juego funcionando y jugable — **terminada**
- **Fase final:** juego completo y documentado — **terminada**

Este archivo se actualiza en cada commit. `[x]` = hecho, `[ ]` = falta.

## Fase actual (≈60%)

- [x] Copiar los recursos nuevos de pixel art a `Recursos/HelicopterRescue/`
- [x] Separar `main`, la ventana, la vista y el juego en clases (`.h` y `.cpp`), sin lambdas
- [x] Menú principal con el logo y los botones nuevos (Salir funcionando)
- [x] Pantalla de instrucciones
- [x] Animación del helicóptero con los frames nuevos
- [x] Fondo que se desplaza (una sola imagen, sin parallax) y franja superior para el HUD
- [x] Obstáculos guardados en un arreglo dinámico de punteros (`Obstaculo**`), con `new` al entrar y `delete` al salir de la pantalla
- [x] HUD con vidas, rescatados, tiempo y nivel; cronómetro con límite de tiempo (ENTER reintenta, ESC vuelve al menú)
- [x] Colisiones con obstáculos, vidas e invulnerabilidad después de un golpe
- [x] Tolerancia de velocidad al aterrizar (aterrizaje brusco quita una vida)
- [x] Rescate de civiles con una cola FIFO (`NodoRescate`) en el helipad
- [x] Disparo del helicóptero con una lista enlazada (`NodoProyectil`)
- [x] Bitácora de eventos con una pila (`NodoEvento`)
- [x] Tres niveles básicos (fondo, meta de civiles y tiempo distintos; ENTER pasa al siguiente)

## Fase final (≈40%)

- [x] Hilo secundario con `QThread` (`CalculadorAmbiente`) que calcula el viento y las turbulencias y las manda con señales y slots
- [x] Reglas especiales del nivel 2: viento constante, combustible limitado y plataformas de repostaje (`PuntoRepostaje`; el 7 de diciembre se cambiaron por bidones en el aire)
- [x] Reglas especiales del nivel 3: turbulencias, artillería apuntada por el hilo secundario (radar) y tolerancia cero al aterrizar
- [x] Enemigos que disparan: drones y helicópteros enemigos, con sus balas en otra lista enlazada
- [x] Oleadas de misiles con una cola FIFO (`ColaMisiles` con `NodoMisil`)
- [x] Puntaje: civiles, drones, helicópteros, misiles y bono al terminar cada nivel
- [x] Manejo de archivos con `fstream` (`GestorArchivos`): nombre del jugador, top 10 de puntajes (ordenamiento por inserción), mejor tiempo por nivel y partida guardada
- [x] Pantalla de selección de niveles (con niveles bloqueados), pantalla de récords con buscador y botón CONTINUE
- [x] Pausa con la tecla P (y automática si la ventana pierde el foco)
- [x] Sonido y música (`Sonidos` con QSoundEffect y QMediaPlayer; los WAV los genera `Herramientas/generar_sonidos.js`); M y N los apagan
- [x] Efectos (explosiones, humo, polvo al aterrizar y brillo al rescatar) en un arreglo dinámico de punteros (`Efecto**`)
- [x] Obstáculos propios de cada escenario (ciudad, selva y nieve)
- [x] Botones LEVELS, RECORDS e INSTRUCTIONS del pack nuevo en el menú (antes eran botones de texto)
- [x] Versión portable para Windows con `windeployqt` (`Herramientas/empaquetar.ps1` arma el .zip; se eligió .zip en lugar de instalador)
- [x] Publicación en GitHub Releases (v1.0 con `HelicopterRescue_Windows.zip`): https://github.com/Alex-Enamorado/HelicopterGame/releases/tag/v1.0
- [x] Presentación para la defensa (`Documentos/Presentacion_Defensa.pptx`, 15 diapositivas con notas del orador)

## Cambios del 7 de diciembre

- [x] Revisión del pack nuevo (`HELICOPTER_RESCUE_asset_pack.zip`): se copiaron las 5 skins del helicóptero y la nave espacial a `Recursos/HelicopterRescue/`
- [x] Skins: `Helicoptero::cargarSkin()` carga los frames de la skin elegida
- [x] Se quitaron las plataformas de repostaje (`PuntoRepostaje`): ahora hay bidones de combustible flotando en el aire (`Recolectable` y `GestorRecolectables` con `Recolectable**`)
- [x] Munición limitada (30 balas al empezar) y cajas de balas que se recogen en el aire (+15)
- [x] Monedas: los drones sueltan 2 y los helicópteros enemigos 3 al ser derribados; se recogen en el aire
- [x] Ruleta de skins (`Ruleta` y `PantallaRuleta`): 10 monedas por giro, monedas y skins guardadas en `skins.txt`
- [x] Botón RULETA armado con las letras del pack (`Herramientas/crear_boton_ruleta.ps1`) y sonidos nuevos de recarga y moneda
- [x] Pantalla de instrucciones, README y `MainApp/DOCUMENTACION.md` actualizados
- [x] Diagramas (clases, bucle, aterrizaje y los nuevos de recolectables y ruleta) y capturas nuevas (menú, instrucciones, nivel 2, ruleta, skin con monedas, sin balas y ruleta sin monedas)
- [x] Informe final, manual técnico, manual de usuario, fuentes y presentación (16 diapositivas) actualizados; la investigación del informe sigue la estructura del PDF (qué es, cómo funciona, por qué, dónde y código) y quedan 5 objetivos específicos
- [x] `CMakeLists.txt` con los nombres exactos de `MainApp.cpp` y `Helicoptero.h` (en Windows daba igual, en Mac o Linux no compilaba)
- [x] Pack nuevo (`HELICOPTER_RESCUE_asset_pack(1).zip`): panel WIND (flecha en 8 direcciones y fuerza 0 a 3) en lugar del texto VIENTO, y corrientes de aire con el viento
- [x] Botón SHOP del pack en lugar del botón RULETA armado a mano (se borró ese script)
- [x] Skin secreta en la ruleta: una skin cualquiera toda en negro, que nunca sale
- [x] Textos, diagramas, capturas y documentos actualizados con estos cambios
- [ ] Publicar en GitHub Releases un .zip nuevo con estos cambios (el v1.0 es de la versión anterior)

## Rosa de los vientos y SHOP (7 de diciembre)

- [x] Panel WIND con la rosa de los vientos del pack (aguja en 8 direcciones, sin aguja en calma) y el anemómetro, que gira más rápido con más fuerza; se quitaron las flechas del `.qrc`
- [x] La ruleta se cambió por un SHOP (`PantallaTienda`): cada skin tiene su precio (15 a 40 monedas en `preciosSkins`), se ve en grande al tocarla y un botón dice COMPRAR, USAR o EN USO; se borraron `Ruleta` y `PantallaRuleta`
- [x] La skin secreta sigue en negro como «???» y no se puede comprar
- [x] Diagramas (clases y compra en el SHOP), capturas (instrucciones, nivel 2, GAME OVER, SHOP, skin con monedas, sin balas y SHOP sin monedas) y documentos actualizados

## Modo arcade (8 de diciembre)

- [x] Botón ARCADE armado con las letras de PLAY y RECORDS del pack (`Herramientas/crear_boton_arcade.ps1`; al rearmar PLAY y RECORDS con el script salen iguales píxel por píxel)
- [x] Modo arcade infinito (`Juego::iniciarArcade`, `Nivel::cargarArcade`): sin meta de civiles ni tiempo límite, se juega hasta perder las 3 vidas
- [x] Cada minuto sube la etapa (+250 puntos): las zonas se repiten (ciudad, selva, nieve) con sus reglas, y en cada vuelta los obstáculos salen más juntos, hay más enemigos, disparan más seguido y hay más misiles
- [x] HUD del arcade: ETAPA en lugar de NIVEL, el tiempo cuenta hacia arriba y los civiles rescatados no tienen meta
- [x] La mejor partida del arcade se guarda en `arcade.txt` (nombre;puntaje;segundos;etapa) y sale en RECORDS como MEJOR ARCADE
- [x] Menú con ARCADE en una cuadrícula de tres columnas (PLAY, CONTINUE, ARCADE / LEVELS, RECORDS, SHOP) e instrucciones con el modo nuevo
- [x] Probado en pantalla con un programa que maneja el juego por código: con etapas de 7 s y 3 s (solo en la prueba) llegó a la etapa 32 y repitió las zonas; con la duración real pasó a la etapa 2 al minuto; `arcade.txt` probado con datos buenos y dañados
- [x] Diagrama de clases, diagrama de lógica del arcade (`Documentos/Diagrama_Arcade.png`), capturas (menú, instrucciones, récords, arcade y GAME OVER del arcade), informe, manuales, presentación (17 diapositivas), README y `MainApp/DOCUMENTACION.md` actualizados

## Artillería visible (8 de diciembre)

- [x] Las explosiones de la artillería del nivel 3 parecían salir de la nada: el aviso era el fogonazo del pack, chico y transparente, en el mismo punto. Ahora cada disparo es una granada (la bala del pack girada hacia arriba) que sale del suelo y sube en 0.7 s hasta el punto donde explota (`Obstaculo::apuntar` y `actualizarRafaga`); el aviso dura lo mismo que antes, así que la dificultad no cambia
- [x] La explosión usa los tres frames del pack (fogonazo, explosión y humo); solo los dos primeros hacen daño
- [x] Estela de humo detrás de cada granada (`Juego::soltarHumoGranadas`): aunque se mire tarde, la columna muestra que el disparo vino del suelo; `GestorEfectos` pasa de 24 a 40 casillas
- [x] Artillería en el techo: apunta adonde iría el helicóptero si siguiera subiendo, y ese punto se bajaba justo al techo, donde el helicóptero queda frenado. Ahora un disparo que se pasa del techo explota igual de lejos pero hacia abajo (`Juego::recibirDisparoArtilleria`)
- [x] Captura del nivel 3 nueva (granada con su estela y explosión; la anterior era de una versión vieja del HUD), informe, manuales, presentación y `MainApp/DOCUMENTACION.md` actualizados

## Choque con el techo (8 de diciembre)

- [x] Si el helicóptero choca contra el techo a más de 300 px/s (el mismo límite que el aterrizaje), pierde una vida y queda «Choque con el techo» en la bitácora (`Juego::revisarLimites`); vale en todos los niveles y no usa la tolerancia cero del nivel 3, que es para los aterrizajes
- [x] Probado en el nivel 1: subiendo a toda velocidad pierde una vida al primer choque y, pegado al techo, ninguna más; subiendo a menos de 200 px/s no pierde vidas; con subidas rápidas repetidas pierde una vida en cada choque
- [x] Pantalla de instrucciones con la regla nueva

## Aterrizaje menos sensible (8 de diciembre)

- [x] El límite para tocar el suelo o el helipad sube de 300 a 400 px/s (`velocidadAterrizajeSegura`): con la gravedad de 900 px/s² bastaba caer 50 píxeles sin empujar para perder una vida; ahora hay que caer unos 90. El techo sigue en 300 px/s con su propia constante (`velocidadTechoSegura`)
- [x] Probado soltando el helicóptero en caída libre en el nivel 1: con 400, las caídas de 50 y 80 px no quitan vida y las de 110 y 150 px sí; con el límite anterior la de 80 px ya quitaba vida
- [x] Instrucciones, diagrama de aterrizaje, prueba 31, informe, manuales, presentación y `MainApp/DOCUMENTACION.md` actualizados con el límite nuevo

## Objetos resaltados (8 de diciembre)

- [x] Todo lo que quita vida al chocar lleva un contorno rojo de pixel art: torres, casas, palmeras, hangares, pinos y búnkers, drones, helicópteros enemigos, misiles y balas enemigas (las del jugador no). Así los obstáculos se distinguen de los edificios y árboles del fondo, que no chocan
- [x] Cómo funciona: `crearContorno()` dibuja la silueta roja del sprite (`crearSilueta` ahora recibe un color) en cada posición de un cuadrado de 3 píxeles alrededor; `Animacion::prepararContornos()` la calcula una vez por frame; el contorno es un `QGraphicsPixmapItem` hijo detrás del objeto (`crearItemContorno`), así se mueve, gira y se borra con él y no cuenta en los choques
- [x] Se probó primero con `QGraphicsDropShadowEffect`, pero el brillo quedaba demasiado tenue; con el contorno nuevo crear un objeto tarda cerca de 1 ms y dibujar la escena, 1.6 ms por cuadro
- [x] Documentos: corregido lo que decía que el techo no hace daño; captura nueva `19_contornos.png` (lámina con los objetos del juego sobre el fondo del nivel 3) e instrucciones; pruebas 28 a 30; informe, manuales, presentación, README y `MainApp/DOCUMENTACION.md` actualizados

## Simplificación del código (7 de diciembre)

Se revisó todo el código para que se pueda explicar línea por línea, sin cambiar cómo funciona el juego. Después de cada cambio se compiló (también con `-Wall -Wextra`, sin advertencias) y se probó en pantalla con un programa que maneja el juego por código.

- [x] Código sin usar: `getCantidad()` y contadores de colas, lista y pila; retornos que nadie usaba; `explicit`; includes que sobraban
- [x] Sin `namespace` anónimos, sin constantes `static` dentro de las clases y sin `const char *const` (ahora `const QString`)
- [x] Funciones largas divididas: `Helicoptero::actualizar`, `Juego::actualizarCuadro`, `procesarTecla`, `ganar`, `procesarDerribos`, constructor del `Hud`, `Nivel::cargar`, `Ruleta::paintEvent` y constructor de `PantallaRuleta`
- [x] Condiciones largas separadas en varios `if`; fórmulas de movimiento en variables; `clamp`, `min`, `max` y `fabs` cambiados por `if`
- [x] Archivos sin `stringstream`: `QString::section` y `toInt`; mismo resultado que antes con datos buenos y dañados
- [x] `ListaProyectiles::eliminarNodo` ya no devuelve el siguiente; el ciclo lo guarda antes de borrar
- [x] Ruleta: botones de skins con un slot cada uno (sin `QButtonGroup`); silueta negra con dos `for` sobre los píxeles (sin `CompositionMode`)
- [x] Sonidos cargados uno por uno, tabla de récords con `rightJustified`/`leftJustified`, viento del HUD con `if`
- [x] Documentos regenerados con el código nuevo

## Opciones de sonido e historia (8 de diciembre)

- [x] `opciones.txt` en la carpeta de cada cuenta: un renglón para la música y otro para los efectos (1 = sí, 0 = no); si no existe, los dos quedan encendidos (`GestorArchivos::leerOpciones` y `guardarOpciones`)
- [x] Cada partida (niveles y arcade) empieza con la música y los efectos que dice `opciones.txt`; las teclas M y N también lo guardan

## Documentos

- [x] `README.md` con instrucciones de compilación, descarga y controles
- [x] `MainApp/DOCUMENTACION.md` actualizado a la versión final
- [x] Capturas del juego terminado (`Documentos/capturas/`)
- [x] Diagrama de clases y diagramas de lógica (`Documentos/Diagrama_*.png`, fuentes en los .html)
- [x] Informe final en Word (`Documentos/Informe_Final_Helicopter_Rescue.docx`), con el código completo en el anexo
- [x] Informe de avance en Word (`Informe_Avance_Helicopter_Rescue.docx`), de la fase anterior
- [x] Manual de usuario en Word (`Documentos/Manual_de_Usuario.docx`)
- [x] Manual técnico en Word (`Documentos/Manual_Tecnico.docx`)
- [x] Documento de fuentes de investigación en Word (`Documentos/Fuentes_de_Investigacion.docx`): solo viñetas con lo investigado y sus fuentes, sin portada ni títulos
- [x] README, manuales, informe y presentación actualizados con los botones nuevos del menú

## Datos por completar a mano

- [ ] Números de cuenta, sección y fecha de entrega en las portadas de los documentos Word
- [ ] Autor y enlace de origen del pack de sprites (sección "Recursos gráficos" del documento de fuentes)
