#include "Juego.h"
#include "Constantes.h"
#include <QRandomGenerator>
#include <cmath>

using namespace std;

// Despues de los dos puntos se construyen la escena y los objetos que necesitan la escena para crearse
Juego::Juego(QObject *objetoPadre)
    : QGraphicsScene(0, 0, anchoEscena, altoEscena, objetoPadre),
      fondo(this), gestorObstaculos(this), efectos(this), recolectables(this), hud(this){
    // Casi todo se mueve en cada cuadro, asi que no conviene que la escena indexe los items
    setItemIndexMethod(QGraphicsScene::NoIndex);
    // Color de la franja de arriba, donde va el HUD
    setBackgroundBrush(QColor(16, 24, 56));

    // La escena se encarga de borrar el helicoptero cuando se destruye
    helicoptero = new Helicoptero();
    helicoptero->setZValue(3);
    addItem(helicoptero);
    // El escudo es hijo del helicoptero: lo sigue, gira con el y se borra con el
    escudo = new Escudo(helicoptero);

    connect(&temporizadorJuego, &QTimer::timeout, this, &Juego::actualizarCuadro);

    // El calculador se mueve al hilo secundario y solo habla con Juego por senales
    calculadorAmbiente = new CalculadorAmbiente();
    calculadorAmbiente->moveToThread(&hiloAmbiente);
    connect(&hiloAmbiente, &QThread::started, calculadorAmbiente, &CalculadorAmbiente::iniciar);
    connect(&hiloAmbiente, &QThread::finished, calculadorAmbiente, &QObject::deleteLater);
    connect(this, &Juego::configurarAmbiente, calculadorAmbiente, &CalculadorAmbiente::configurar);
    connect(calculadorAmbiente, &CalculadorAmbiente::vientoCalculado, this, &Juego::recibirViento);
    connect(this, &Juego::radarActualizado, calculadorAmbiente, &CalculadorAmbiente::actualizarRadar);
    connect(calculadorAmbiente, &CalculadorAmbiente::disparoArtilleria, this, &Juego::recibirDisparoArtilleria);
    connect(calculadorAmbiente, &CalculadorAmbiente::guiaMisiles, this, &Juego::recibirGuiaMisiles);
    hiloAmbiente.start();
}

// El punto de rescate se creo con new, asi que se libera aqui
Juego::~Juego(){
    // Primero se detiene el hilo y se espera a que termine; el calculador se borra con deleteLater
    hiloAmbiente.quit();
    hiloAmbiente.wait();
    borrarPuntoRescate();
    // Si se cierra la ventana en plena partida, las monedas recogidas no se pierden
    guardarMonedas();
}

void Juego::iniciar(int numeroNivel, int puntajeInicial){
    modoArcade = false;
    puntaje = puntajeInicial;
    puntajeInicioNivel = puntajeInicial;
    nivel.cargar(numeroNivel);
    empezar();
}

// Modo arcade: no hay meta de civiles ni tiempo limite, se juega hasta perder las vidas.
// Cada minuto sube la etapa: ciudad, selva y despues siempre nieve, y todo se pone mas dificil
void Juego::iniciarArcade(){
    modoArcade = true;
    puntaje = 0;
    puntajeInicioNivel = 0;
    etapa = 1;
    nivel.cargarArcade(etapa);
    empezar();
}

// Lo que hacen igual los niveles y el arcade al empezar
void Juego::empezar(){
    // El helicoptero usa la skin que el jugador eligio en el SHOP (skins.txt)
    Garaje garaje = archivos.leerGaraje();
    helicoptero->cargarSkin(carpetasSkins[garaje.skinActual]);
    // Sin el arma no se dispara con X, y sin el escudo la C no hace nada
    tieneArma = garaje.tieneMejora[mejoraArma];
    tieneEscudo = garaje.tieneMejora[mejoraEscudo];
    monedasGuardadas = garaje.monedas;
    monedasNivel = 0;
    // Musica y efectos como los dejo el jugador en la pantalla AUDIO (opciones.txt)
    OpcionesAudio opciones = archivos.leerOpciones();
    sonidos.setMusicaActiva(opciones.musica);
    sonidos.setEfectosActivos(opciones.efectos);
    sonidos.setVolumenMusica(opciones.volumenMusica);
    sonidos.setVolumenEfectos(opciones.volumenEfectos);
    reiniciarPartida();
    relojEntreCuadros.start();
    nanosegundosAnteriores = 0;
    temporizadorJuego.start(16);
    sonidos.detenerMusica();
    sonidos.iniciarMusica();
}

// La cuenta que inicio sesion: su nombre sale en los records y sus monedas, skins, mejoras,
// partida y progreso se guardan en su carpeta
void Juego::setJugador(const QString &nombre){
    nombreJugador = nombre;
    archivos.setUsuario(nombre);
}

void Juego::detener(){
    temporizadorJuego.stop();
    guardarMonedas();
    sonidos.detenerMusica();
}

// Deja todo como al principio del nivel
void Juego::reiniciarPartida(){
    gestorObstaculos.vaciar();
    efectos.vaciar();
    recolectables.vaciar();
    proyectiles.vaciar();
    balasEnemigas.vaciar();
    misiles.vaciar();
    bitacora.vaciar();
    borrarPuntoRescate();
    soltarTeclas();
    // El helicoptero empieza apoyado en el suelo, listo para despegar
    helicoptero->reiniciar(150, 0);
    helicoptero->aterrizar(alturaSuelo);
    escudo->apagar();
    fondo.cargar(nivel.getRutaFondo());
    // Hasta que el radar del hilo mande su primer calculo, los misiles apuntan al helicoptero
    guiaMisilesX = centroHelicopteroX();
    guiaMisilesY = centroHelicopteroY();

    // El hilo recibe el viento del nivel; mientras llega el primer calculo no hay viento
    emit configurarAmbiente(nivel.getVientoX(), nivel.getVientoY(), nivel.getTurbulencia(), nivel.getTieneArtilleria());
    vientoActualX = 0;
    vientoActualY = 0;
    helicoptero->setViento(0, 0);
    hud.mostrarViento(0, 0, 0);

    estado = JUGANDO;
    hud.setModoArcade(modoArcade);
    tiempoJugado = 0;
    vidas = vidasMaximas;
    rescatados = 0;
    metaRescatados = nivel.getMetaCiviles();
    tiempoLimite = nivel.getTiempoLimite();
    tiempoRestante = tiempoLimite;
    distanciaParaSiguiente = 300;
    obstaculosDesdeRescate = 0;
    tiempoAbordaje = 0;
    tiempoDesdeDisparo = 1;
    tiempoHumo = 0;
    tiempoHumoGranadas = 0;
    tiempoCorriente = 0;
    combustible = 100;
    distanciaParaRecolectable = 500;
    tocaCombustible = false;
    municion = municionInicial;
    tiempoParaOleada = nivel.getIntervaloOleada();
    misilesPorLanzar = 0;
    tiempoEntreMisiles = 0;

    hud.ocultarMensaje();
    hud.ocultarAlerta();
    hud.mostrarNivel(nivel.getRutaBanner(), nivel.getNombre());
    tiempoBannerNivel = 2.5;
    mostrarDatosEnHud();
    hud.mostrarCombustible(nivel.getUsaCombustible(), combustible);
    hud.mostrarMunicion(municion);
    hud.mostrarMonedas(monedasGuardadas + monedasNivel);
    hud.mostrarEscudo(tieneEscudo, 0, 0);
}

// Bucle principal: el QTimer lo llama cada 16 ms aproximadamente
void Juego::actualizarCuadro(){
    double segundosTranscurridos = calcularTiempoDelCuadro();

    // El helicoptero se sigue actualizando al perder, para que se vea la caida
    helicoptero->actualizar(segundosTranscurridos);
    revisarLimites();

    if(estado != JUGANDO){
        // Al terminar el mundo se congela, pero las explosiones terminan de verse
        efectos.actualizar(segundosTranscurridos, 0);
        return;
    }

    moverMundo(segundosTranscurridos);
    escudo->actualizar(segundosTranscurridos);
    revisarReglas(segundosTranscurridos);
    actualizarTiempoLimite(segundosTranscurridos);

    // El radar del hilo secundario recibe donde esta el helicoptero (para la artilleria y los misiles)
    double velocidadX = helicoptero->getVelocidadX();
    double velocidadY = helicoptero->getVelocidadY();
    emit radarActualizado(centroHelicopteroX(), centroHelicopteroY(), velocidadX, velocidadY);

    actualizarHud(segundosTranscurridos);
}

// Segundos que pasaron desde el cuadro anterior.
// Se usan nanosegundos: con restart() en milisegundos enteros se perdia
// la fraccion de cada cuadro y el cronometro se atrasaba cerca de un 3%
double Juego::calcularTiempoDelCuadro(){
    qint64 nanosegundosActuales = relojEntreCuadros.nsecsElapsed();
    qint64 nanosegundosPasados = nanosegundosActuales - nanosegundosAnteriores;
    nanosegundosAnteriores = nanosegundosActuales;
    double segundosTranscurridos = nanosegundosPasados / 1000000000.0;

    // Si la ventana se congela un momento, se evita un salto muy grande
    if(segundosTranscurridos > 0.05){
        segundosTranscurridos = 0.05;
    }
    return segundosTranscurridos;
}

// Mueve todo lo que hay en la escena: fondo, obstaculos, efectos, recolectables, balas, misiles y helipad
void Juego::moverMundo(double segundosTranscurridos){
    // El cartel del nivel se esconde solo despues de unos segundos
    if(tiempoBannerNivel > 0){
        tiempoBannerNivel -= segundosTranscurridos;
        if(tiempoBannerNivel <= 0){
            hud.ocultarNivel();
        }
    }

    double avance = moverCamara();
    fondo.desplazar(avance);
    gestorObstaculos.actualizar(segundosTranscurridos, avance);
    dispararEnemigos(segundosTranscurridos);
    efectos.actualizar(segundosTranscurridos, avance);
    recolectables.actualizar(segundosTranscurridos, avance);
    proyectiles.actualizar(segundosTranscurridos, avance);
    balasEnemigas.actualizar(segundosTranscurridos, avance);
    actualizarMisiles(segundosTranscurridos, avance);
    proyectiles.revisarImpactos(gestorObstaculos);
    proyectiles.revisarImpactosMisiles(misiles);
    procesarDerribos();
    tiempoDesdeDisparo += segundosTranscurridos;

    if(puntoRescate != nullptr){
        puntoRescate->actualizar(segundosTranscurridos, avance);
        // Si se paso de largo, los civiles que quedaban se pierden
        if(puntoRescate->salioDePantalla()){
            borrarPuntoRescate();
        }
    }

    generarElementos(avance);
    generarRecolectables(avance);
}

// Choques, recolectables, rescate, combustible, humo y corrientes de viento
void Juego::revisarReglas(double segundosTranscurridos){
    revisarColisiones();
    revisarRecolectables();
    procesarDerribos();
    actualizarRescate(segundosTranscurridos);
    actualizarCombustible(segundosTranscurridos);
    soltarHumo(segundosTranscurridos);
    soltarHumoGranadas(segundosTranscurridos);
    soltarCorrientes(segundosTranscurridos);
}

// Cuenta hacia atras el tiempo del nivel; en 0 se pierde. En el arcade no hay tiempo limite
void Juego::actualizarTiempoLimite(double segundosTranscurridos){
    if(estado != JUGANDO){
        return;
    }
    if(modoArcade){
        actualizarEtapa(segundosTranscurridos);
        return;
    }
    tiempoRestante -= segundosTranscurridos;
    if(tiempoRestante <= 0){
        tiempoRestante = 0;
        perder("Se acabo el tiempo");
    }
}

// Arcade: el tiempo cuenta hacia arriba y cada segundosPorEtapa sube la etapa.
// Carga la zona de la etapa (fondo, viento y reglas), se llena el tanque y se suma un bono
void Juego::actualizarEtapa(double segundosTranscurridos){
    tiempoJugado += segundosTranscurridos;
    double finDeEtapa = etapa * segundosPorEtapa;
    if(tiempoJugado < finDeEtapa){
        return;
    }

    etapa++;
    puntaje += bonoEtapa;
    nivel.cargarArcade(etapa);
    fondo.cargar(nivel.getRutaFondo());
    emit configurarAmbiente(nivel.getVientoX(), nivel.getVientoY(), nivel.getTurbulencia(), nivel.getTieneArtilleria());
    // El tanque se llena por si la nueva zona gasta combustible
    combustible = 100;
    helicoptero->setSinCombustible(false);
    tiempoParaOleada = nivel.getIntervaloOleada();

    hud.mostrarNivel(nivel.getRutaBanner(), nivel.getNombre());
    tiempoBannerNivel = 2.5;
    registrarEvento("Etapa " + QString::number(etapa));
    sonidos.reproducir(SONIDO_VICTORIA);
}

// En el arcade el HUD muestra la etapa y el tiempo jugado; en los niveles, el nivel y el tiempo que queda
void Juego::mostrarDatosEnHud(){
    if(modoArcade){
        hud.actualizar(vidas, rescatados, 0, tiempoJugado, etapa, puntaje);
    } else {
        hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, nivel.getNumero(), puntaje);
    }
}

// Pasa al HUD los datos de este cuadro
void Juego::actualizarHud(double segundosTranscurridos){
    mostrarDatosEnHud();
    // Si se perdio o se gano en este cuadro, el panel de viento se queda en calma
    if(estado == JUGANDO){
        hud.mostrarViento(vientoActualX, vientoActualY, segundosTranscurridos);
    }
    hud.mostrarCombustible(nivel.getUsaCombustible(), combustible);
    hud.mostrarMunicion(municion);
    hud.mostrarMonedas(monedasGuardadas + monedasNivel);
    hud.mostrarEscudo(tieneEscudo, escudo->getTiempoActivo(), escudo->getTiempoRecarga());
    hud.actualizarAlerta(segundosTranscurridos);
}

// Slot que recibe el viento calculado en el hilo secundario (se ejecuta en el hilo principal)
void Juego::recibirViento(double vientoX, double vientoY){
    vientoActualX = vientoX;
    vientoActualY = vientoY;
    if(estado == JUGANDO){
        helicoptero->setViento(vientoX, vientoY);
    } else {
        helicoptero->setViento(0, 0);
    }
}

// Slot que recibe del hilo secundario el punto donde va a explotar un disparo de artilleria
void Juego::recibirDisparoArtilleria(double objetivoX, double objetivoY){
    if(estado != JUGANDO){
        return;
    }
    // El hilo apunta adonde iria el helicoptero si siguiera subiendo, pero el techo lo frena.
    // Si el punto queda por encima del limite no se pega al techo (ahi le daria siempre al
    // helicoptero frenado): explota igual de lejos del limite pero hacia abajo, como un tiro errado
    double limiteArriba = altoHud + 30;
    if(objetivoY < limiteArriba){
        double sePaso = limiteArriba - objetivoY;
        objetivoY = limiteArriba + sePaso;
    }
    // Se mantiene dentro de la zona de juego
    if(objetivoY > alturaSuelo - 40){
        objetivoY = alturaSuelo - 40;
    }
    if(objetivoX < 40){
        objetivoX = 40;
    }
    if(objetivoX > anchoEscena - 40){
        objetivoX = anchoEscena - 40;
    }
    gestorObstaculos.crearRafaga(objetivoX, objetivoY);
}

// Slot que recibe del radar del hilo secundario el punto hacia donde vuelan los misiles.
// Solo lo guarda: los misiles se mueven en el bucle principal, porque la escena es de este hilo
void Juego::recibirGuiaMisiles(double objetivoX, double objetivoY){
    guiaMisilesX = objetivoX;
    guiaMisilesY = objetivoY;
}

// El techo es la franja del HUD. El suelo es la calle, o el helipad si esta encima de uno
void Juego::revisarLimites(){
    if(helicoptero->y() < altoHud){
        // Si choca contra el techo muy rapido (mas de velocidadTechoSegura), el golpe lo dana.
        // La velocidad se revisa antes de tocarTecho(), que la deja en 0 (negativa = subiendo)
        bool golpeFuerte = false;
        if(helicoptero->getVelocidadY() < -velocidadTechoSegura){
            golpeFuerte = true;
        }
        if(estado != JUGANDO){
            golpeFuerte = false;
        }
        if(helicoptero->esInvulnerable()){
            golpeFuerte = false;
        }
        if(golpeFuerte){
            // En el nivel 3 hay tolerancia cero: se pierden todas las vidas que quedaban
            if(nivel.getToleranciaCero()){
                vidas = 1;
                recibirDanio("Choque con el techo (tolerancia cero)");
            } else {
                recibirDanio("Choque con el techo");
            }
        }
        helicoptero->tocarTecho(altoHud);
    }

    double superficie = alturaSuelo;
    bool sobreHelipad = false;
    if(puntoRescate != nullptr){
        sobreHelipad = puntoRescate->estaSobreHelipad(helicoptero);
    }
    if(sobreHelipad){
        superficie = puntoRescate->getAlturaHelipad();
    }

    aterrizadoEnHelipad = false;
    double baseHelicoptero = helicoptero->y() + helicoptero->pixmap().height();
    if(baseHelicoptero > superficie){
        // Tolerancia de velocidad: si llega al suelo muy rapido, el golpe lo dana
        bool aterrizajeBrusco = false;
        if(helicoptero->getVelocidadY() > velocidadAterrizajeSegura){
            aterrizajeBrusco = true;
        }
        if(estado != JUGANDO){
            aterrizajeBrusco = false;
        }
        if(helicoptero->esInvulnerable()){
            aterrizajeBrusco = false;
        }
        if(aterrizajeBrusco){
            // En el nivel 3 hay tolerancia cero: se pierden todas las vidas que quedaban
            if(nivel.getToleranciaCero()){
                vidas = 1;
                recibirDanio("Aterrizaje brusco (tolerancia cero)");
            } else {
                recibirDanio("Aterrizaje brusco");
            }
        }
        // Polvo solo cuando llega desde el aire (apoyado, la velocidad es casi 0)
        if(estado == JUGANDO && helicoptero->getVelocidadY() > 120){
            efectos.crear(POLVO, centroHelicopteroX(), superficie);
        }
        helicoptero->aterrizar(superficie);
        aterrizadoEnHelipad = sobreHelipad;
        // Sin combustible ya no puede despegar: si toca el suelo antes de recoger un bidon, pierde
        if(estado == JUGANDO && combustible <= 0){
            perder("Se acabo el combustible");
        }
    }
}

// Si el helicoptero pasa el limite de la camara, se queda ahi y avanza el mundo.
// Devuelve cuantos pixeles se movio el mundo en este cuadro.
double Juego::moverCamara(){
    double avance = 0;
    if(helicoptero->x() > limiteCamara){
        avance = helicoptero->x() - limiteCamara;
        helicoptero->setX(limiteCamara);
    }
    return avance;
}

// Cada cierta distancia recorrida aparece algo nuevo por la derecha:
// normalmente un obstaculo y, cada dos obstaculos, un punto de rescate
void Juego::generarElementos(double avance){
    distanciaParaSiguiente -= avance;
    if(distanciaParaSiguiente > 0){
        return;
    }

    // Cada dos obstaculos aparece un punto de rescate (si no hay otro en pantalla)
    if(puntoRescate == nullptr && obstaculosDesdeRescate >= 2){
        // Como maximo 3 civiles por punto; en los niveles nunca mas de los que faltan
        int cantidadCiviles = 3;
        if(!modoArcade){
            int faltan = metaRescatados - rescatados;
            if(faltan < cantidadCiviles){
                cantidadCiviles = faltan;
            }
        }
        puntoRescate = new PuntoRescate(this, anchoEscena + 20, cantidadCiviles);
        obstaculosDesdeRescate = 0;
        // Se deja espacio libre para que se pueda aterrizar sin chocar
        distanciaParaSiguiente = 700;
    } else {
        gestorObstaculos.crearObstaculo(nivel.getProbabilidadDron(), nivel.getProbabilidadHeli(), nivel.getNumero());
        obstaculosDesdeRescate++;
        // El siguiente aparece a una distancia al azar entre la minima y la maxima del nivel
        int separacionMinima = nivel.getSeparacionMinima();
        int separacionMaxima = nivel.getSeparacionMaxima();
        distanciaParaSiguiente = QRandomGenerator::global()->bounded(separacionMinima, separacionMaxima);
    }
}

// collidesWithItem compara la forma real de los sprites (solo los pixeles visibles)
void Juego::revisarColisiones(){
    if(helicoptero->esInvulnerable()){
        return;
    }

    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        // Las casillas vacias, lo ya derribado y el humo de la artilleria no hacen dano
        if(obstaculo == nullptr){
            continue;
        }
        if(obstaculo->estaDerribado()){
            continue;
        }
        if(!obstaculo->esPeligroso()){
            continue;
        }
        if(helicoptero->collidesWithItem(obstaculo)){
            // El dron se destruye al chocar; la torre y la casa se quedan
            if(obstaculo->esDestructible()){
                obstaculo->derribar(false);
            }
            // La granada de la artilleria explota donde toca al helicoptero
            if(obstaculo->esGranada()){
                obstaculo->explotar();
            }
            recibirImpacto(obstaculo->descripcionChoque());
            return;
        }
    }

    // Un misil que toca al helicoptero explota y quita una vida
    Misil *misilQueToca = misiles.buscarImpacto(helicoptero);
    if(misilQueToca != nullptr){
        misilQueToca->derribar(false);
        recibirImpacto("Impacto de misil");
        return;
    }

    // La bala enemiga que toca al helicoptero se borra de su lista y quita una vida
    if(balasEnemigas.revisarImpactoCon(helicoptero)){
        recibirImpacto("Impacto de bala enemiga");
    }
}

// Los drones y helicopteros enemigos que ya estan en pantalla, delante del jugador, le disparan
void Juego::dispararEnemigos(double segundosTranscurridos){
    double intervalo = nivel.getIntervaloDisparoEnemigo();
    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo == nullptr){
            continue;
        }
        if(!obstaculo->puedeDisparar()){
            continue;
        }
        if(obstaculo->estaDerribado()){
            continue;
        }
        bool enPantalla = obstaculo->x() + obstaculo->pixmap().width() < anchoEscena;
        bool estaDelante = obstaculo->x() > helicoptero->x() + helicoptero->pixmap().width();
        // Solo cuenta el tiempo para disparar mientras se ve y esta delante del jugador
        if(enPantalla && estaDelante){
            if(obstaculo->listoParaDisparar(segundosTranscurridos, intervalo)){
                crearBalaEnemiga(obstaculo);
            }
        }
    }
}

// La bala sale del centro del enemigo hacia donde esta el helicoptero en ese momento
void Juego::crearBalaEnemiga(Obstaculo *tirador){
    double origenX = tirador->x() + tirador->pixmap().width() / 2.0;
    double origenY = tirador->y() + tirador->pixmap().height() / 2.0;
    double distanciaX = centroHelicopteroX() - origenX;
    double distanciaY = centroHelicopteroY() - origenY;
    double distancia = sqrt(distanciaX * distanciaX + distanciaY * distanciaY);
    if(distancia < 1){
        return;
    }
    // Se divide entre la distancia para que la rapidez sea siempre 260 px/s
    double rapidez = 260;
    double velocidadX = distanciaX / distancia * rapidez;
    double velocidadY = distanciaY / distancia * rapidez;
    Proyectil *bala = new Proyectil(origenX, origenY, velocidadX, velocidadY, true);
    bala->setZValue(2);
    addItem(bala);
    balasEnemigas.insertar(bala);
}

// Mientras el helicoptero esta aterrizado en el helipad, sube un civil cada 0.8 segundos
void Juego::actualizarRescate(double segundosTranscurridos){
    // Solo suben civiles si se esta jugando, esta apoyado en el helipad y quedan civiles
    bool puedenSubir = true;
    if(estado != JUGANDO){
        puedenSubir = false;
    }
    if(!aterrizadoEnHelipad){
        puedenSubir = false;
    }
    if(puntoRescate == nullptr){
        puedenSubir = false;
    } else if(!puntoRescate->tieneCiviles()){
        puedenSubir = false;
    }
    if(!puedenSubir){
        tiempoAbordaje = 0;
        return;
    }

    tiempoAbordaje += segundosTranscurridos;
    if(tiempoAbordaje >= 0.8){
        tiempoAbordaje = 0;
        puntoRescate->subirCivil();
        rescatados++;
        puntaje += 100;
        // Cada civil da una moneda: asi se junta para el arma aunque todavia no se pueda disparar
        monedasNivel += monedasPorRescate;
        efectos.crear(BRILLO, centroHelicopteroX(), helicoptero->y());
        sonidos.reproducir(SONIDO_RESCATE);
        registrarEvento("Civil rescatado");
        // En el arcade no hay meta: se sigue rescatando hasta perder
        if(!modoArcade && rescatados >= metaRescatados){
            ganar();
        }
    }
}

void Juego::borrarPuntoRescate(){
    delete puntoRescate;
    puntoRescate = nullptr;
}

// Cada cierta distancia aparece un recolectable flotando por la derecha, a una altura al azar.
// En el nivel 1 solo hay cajas de balas; en los niveles con combustible se alternan con bidones
// y, si queda menos de la mitad del tanque, siempre sale un bidon
void Juego::generarRecolectables(double avance){
    distanciaParaRecolectable -= avance;
    if(distanciaParaRecolectable > 0){
        return;
    }
    distanciaParaRecolectable = QRandomGenerator::global()->bounded(800, 1200);

    TipoRecolectable tipo = MUNICION;
    if(nivel.getUsaCombustible()){
        if(tocaCombustible){
            tipo = COMBUSTIBLE;
        }
        if(combustible < 50){
            tipo = COMBUSTIBLE;
        }
    }
    // Se alterna: si esta vez tocaba bidon, la siguiente no, y al reves
    tocaCombustible = !tocaCombustible;
    double alturaY = QRandomGenerator::global()->bounded(altoHud + 50, 380);
    recolectables.crear(tipo, anchoEscena + 30, alturaY);
}

// El helicoptero recoge lo que toca mientras vuela
void Juego::revisarRecolectables(){
    if(estado != JUGANDO){
        return;
    }
    if(helicoptero->estaDestruido()){
        return;
    }
    // recoger() pone en tipo lo que se recogio; se repite por si toca varios a la vez
    TipoRecolectable tipo = COMBUSTIBLE;
    while(recolectables.recoger(helicoptero, tipo)){
        efectos.crear(BRILLO, centroHelicopteroX(), centroHelicopteroY());
        if(tipo == COMBUSTIBLE){
            recogerCombustible();
        } else if(tipo == MUNICION){
            recogerMunicion();
        } else {
            recogerMoneda();
        }
    }
}

// Repostaje en el aire: cada bidon llena 35% del tanque
void Juego::recogerCombustible(){
    combustible += 35;
    if(combustible > 100){
        combustible = 100;
    }
    helicoptero->setSinCombustible(false);
    registrarEvento("Repostaje en el aire");
    sonidos.reproducir(SONIDO_REPOSTAJE);
}

// Cada caja da balasPorCaja balas, sin pasar del maximo
void Juego::recogerMunicion(){
    municion += balasPorCaja;
    if(municion > municionMaxima){
        municion = municionMaxima;
    }
    sonidos.reproducir(SONIDO_RECARGA);
}

// La moneda se cuenta aqui y se guarda en skins.txt al terminar o salir del nivel
void Juego::recogerMoneda(){
    monedasNivel++;
    sonidos.reproducir(SONIDO_MONEDA);
}

// Al derribar un enemigo caen monedas en fila, separadas 28 px y centradas donde exploto
void Juego::soltarMonedas(double centroX, double centroY, int cantidad){
    double anchoFila = (cantidad - 1) * 28;
    double primeraX = centroX - anchoFila / 2.0;
    for(int i = 0; i < cantidad; i++){
        recolectables.crear(MONEDA, primeraX + i * 28, centroY);
    }
}

// Suma a skins.txt las monedas recogidas desde la ultima vez (se gastan en el SHOP)
void Juego::guardarMonedas(){
    if(monedasNivel == 0){
        return;
    }
    Garaje garaje = archivos.leerGaraje();
    garaje.monedas += monedasNivel;
    archivos.guardarGaraje(garaje);
    monedasGuardadas = garaje.monedas;
    monedasNivel = 0;
}

// En los niveles 2 y 3 el rotor gasta combustible; se recupera recogiendo bidones en el aire
void Juego::actualizarCombustible(double segundosTranscurridos){
    if(!nivel.getUsaCombustible()){
        return;
    }
    if(estado != JUGANDO){
        return;
    }

    double gasto = 1.5;
    if(helicoptero->estaEmpujando()){
        gasto += 3.5;
    }
    combustible -= gasto * segundosTranscurridos;
    if(combustible <= 0){
        combustible = 0;
        if(!helicoptero->estaSinCombustible()){
            helicoptero->setSinCombustible(true);
            hud.mostrarAlerta("SIN COMBUSTIBLE", 3);
        }
    }
}

// Crea una bala en la punta del helicoptero; hay que esperar 0.25 s entre disparos y tener balas
void Juego::disparar(){
    // El arma se compra en el SHOP
    if(!tieneArma){
        hud.mostrarAlerta("COMPRA EL ARMA EN EL SHOP", 1.5);
        return;
    }
    if(tiempoDesdeDisparo < 0.25){
        return;
    }
    if(helicoptero->estaDestruido()){
        return;
    }
    if(municion <= 0){
        hud.mostrarAlerta("SIN BALAS: RECOGE UNA CAJA", 1.5);
        return;
    }
    tiempoDesdeDisparo = 0;
    municion--;

    double puntaX = helicoptero->x() + helicoptero->pixmap().width() - 16;
    double centroY = helicoptero->y() + helicoptero->pixmap().height() / 2.0 + 8;
    Proyectil *bala = new Proyectil(puntaX, centroY, 700, 0, false);
    bala->setZValue(2);
    addItem(bala);
    proyectiles.insertar(bala);
    sonidos.reproducir(SONIDO_DISPARO);
}

// El escudo se compra en el SHOP; dura duracionEscudo segundos y se recarga en recargaEscudo
void Juego::activarEscudo(){
    if(!tieneEscudo){
        hud.mostrarAlerta("COMPRA EL ESCUDO EN EL SHOP", 1.5);
        return;
    }
    if(helicoptero->estaDestruido()){
        return;
    }
    if(!escudo->estaListo()){
        return;
    }
    escudo->activar();
    sonidos.reproducir(SONIDO_RECARGA);
}

// Guarda el evento en la pila con el tiempo de juego en que ocurrio
void Juego::registrarEvento(const QString &descripcion){
    // En los niveles el tiempo de juego es lo que se gasto del limite; en el arcade, el tiempo jugado
    double segundos = tiempoLimite - tiempoRestante;
    if(modoArcade){
        segundos = tiempoJugado;
    }
    QString momento = Hud::formatearTiempo(segundos);
    bitacora.apilar("[" + momento + "] " + descripcion);
}

// Saca de la pila los ultimos 5 eventos; como es LIFO salen del mas nuevo al mas viejo
QString Juego::textoBitacora(){
    QString texto = "Ultimos eventos:";
    int mostrados = 0;
    while(!bitacora.estaVacia() && mostrados < 5){
        texto += "\n" + bitacora.desapilar();
        mostrados++;
    }
    if(mostrados == 0){
        texto += "\n(ninguno)";
    }
    return texto;
}

// Choques con obstaculos, misiles y balas enemigas: con el escudo encendido no quitan vida.
// Los golpes contra el techo y los aterrizajes bruscos no pasan por aqui: el escudo no los evita
void Juego::recibirImpacto(const QString &causa){
    if(escudo->estaActivo()){
        return;
    }
    recibirDanio(causa);
}

void Juego::recibirDanio(const QString &causa){
    registrarEvento(causa);
    sonidos.reproducir(SONIDO_GOLPE);
    vidas--;
    if(vidas <= 0){
        vidas = 0;
        efectos.crear(EXPLOSION_GRANDE, centroHelicopteroX(), centroHelicopteroY());
        helicoptero->destruir();
        perder(causa + "\nEl helicoptero fue destruido");
    } else {
        efectos.crear(EXPLOSION_PEQUENA, centroHelicopteroX(), centroHelicopteroY());
        helicoptero->recibirGolpe();
    }
}

// Lo que se derribo en este cuadro explota y se libera
void Juego::procesarDerribos(){
    procesarObstaculosDerribados();
    procesarMisilesDerribados();
}

// Los obstaculos derribados (por una bala o por un choque) explotan y se liberan
void Juego::procesarObstaculosDerribados(){
    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo == nullptr){
            continue;
        }
        if(!obstaculo->estaDerribado()){
            continue;
        }
        double centroX = obstaculo->x() + obstaculo->pixmap().width() / 2.0;
        double centroY = obstaculo->y() + obstaculo->pixmap().height() / 2.0;
        efectos.crear(EXPLOSION_GRANDE, centroX, centroY);
        sonidos.reproducir(SONIDO_EXPLOSION);
        if(obstaculo->fueDerribadoPorJugador()){
            puntaje += obstaculo->getPuntos();
            registrarEvento(obstaculo->descripcionDerribo());
            soltarMonedas(centroX, centroY, obstaculo->getMonedas());
        }
        gestorObstaculos.destruir(i);
    }
}

// Los misiles que explotaron (por una bala, contra el helicoptero o contra el suelo)
void Juego::procesarMisilesDerribados(){
    Misil *misil = misiles.buscarDerribado();
    while(misil != nullptr){
        double centroX = misil->x() + misil->pixmap().width() / 2.0;
        double centroY = misil->y() + misil->pixmap().height() / 2.0;
        efectos.crear(EXPLOSION_PEQUENA, centroX, centroY);
        sonidos.reproducir(SONIDO_EXPLOSION);
        if(misil->fueDerribadoPorJugador()){
            puntaje += 75;
            registrarEvento("Misil derribado");
        }
        misil->terminar();
        misil = misiles.buscarDerribado();
    }
}

// Oleadas: cada cierto tiempo hay un aviso y se lanzan varios misiles, uno detras de otro
void Juego::actualizarMisiles(double segundosTranscurridos, double avance){
    if(nivel.getMisilesPorOleada() > 0){
        tiempoParaOleada -= segundosTranscurridos;
        if(tiempoParaOleada <= 0){
            tiempoParaOleada = nivel.getIntervaloOleada();
            misilesPorLanzar = nivel.getMisilesPorOleada();
            tiempoEntreMisiles = 1.0;   // un segundo de aviso antes del primero
            hud.mostrarAlerta("ALERTA: MISILES", 2);
            sonidos.reproducir(SONIDO_ALARMA);
        }
    }

    if(misilesPorLanzar > 0){
        tiempoEntreMisiles -= segundosTranscurridos;
        if(tiempoEntreMisiles <= 0){
            lanzarMisil();
            misilesPorLanzar--;
            tiempoEntreMisiles = 0.7;
        }
    }

    // Los misiles corrigen su altura hacia el punto que calculo el hilo secundario
    misiles.actualizar(segundosTranscurridos, avance, guiaMisilesX, guiaMisilesY);
}

// El misil sale por la derecha, cerca de la altura a la que va el helicoptero
void Juego::lanzarMisil(){
    double alturaY = centroHelicopteroY() + QRandomGenerator::global()->bounded(-70, 71);
    if(alturaY < altoHud + 20){
        alturaY = altoHud + 20;
    }
    if(alturaY > alturaSuelo - 40){
        alturaY = alturaSuelo - 40;
    }
    Misil *misil = new Misil(anchoEscena + 20, alturaY);
    misil->setZValue(2);
    addItem(misil);
    misiles.encolar(misil);
}

// Mientras esta danado sale humo seguido; con una sola vida, de vez en cuando
void Juego::soltarHumo(double segundosTranscurridos){
    double intervalo = 0;
    if(helicoptero->esInvulnerable()){
        intervalo = 0.15;
    } else if(vidas == 1){
        intervalo = 0.4;
    }
    if(intervalo == 0){
        return;
    }
    tiempoHumo -= segundosTranscurridos;
    if(tiempoHumo <= 0){
        tiempoHumo = intervalo;
        efectos.crear(HUMO, centroHelicopteroX() - 30, centroHelicopteroY() - 10);
    }
}

// Cada granada de artilleria que sube deja una estela de humo: aunque se mire tarde, la columna
// de humo muestra que el disparo vino desde el suelo
void Juego::soltarHumoGranadas(double segundosTranscurridos){
    tiempoHumoGranadas -= segundosTranscurridos;
    if(tiempoHumoGranadas > 0){
        return;
    }
    tiempoHumoGranadas = 0.06;
    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo == nullptr){
            continue;
        }
        if(!obstaculo->esGranada()){
            continue;
        }
        // El humo sale de la cola de la granada, que es la parte de abajo
        double colaX = obstaculo->x() + obstaculo->pixmap().width() / 2.0;
        double colaY = obstaculo->y() + obstaculo->pixmap().height();
        efectos.crear(HUMO, colaX, colaY);
    }
}

// Con viento horizontal cruzan corrientes de aire; mas fuerte el viento, mas seguido aparecen
void Juego::soltarCorrientes(double segundosTranscurridos){
    int fuerza = Hud::fuerzaViento(vientoActualX, vientoActualY);
    if(fuerza == 0){
        return;
    }
    // Las corrientes solo salen cuando el viento sopla de lado
    bool hayVientoDeLado = false;
    if(vientoActualX > 10){
        hayVientoDeLado = true;
    }
    if(vientoActualX < -10){
        hayVientoDeLado = true;
    }
    if(!hayVientoDeLado){
        return;
    }
    tiempoCorriente -= segundosTranscurridos;
    if(tiempoCorriente > 0){
        return;
    }
    tiempoCorriente = 0.9 / fuerza;
    int limiteAbajo = (int)alturaSuelo - 80;
    double posicionX = QRandomGenerator::global()->bounded(100, anchoEscena - 100);
    double posicionY = QRandomGenerator::global()->bounded(altoHud + 60, limiteAbajo);
    if(vientoActualX > 0){
        efectos.crear(CORRIENTE_DERECHA, posicionX, posicionY);
    } else {
        efectos.crear(CORRIENTE_IZQUIERDA, posicionX, posicionY);
    }
}

double Juego::centroHelicopteroX() const{
    return helicoptero->x() + helicoptero->pixmap().width() / 2.0;
}

double Juego::centroHelicopteroY() const{
    return helicoptero->y() + helicoptero->pixmap().height() / 2.0;
}

void Juego::perder(const QString &causa){
    estado = PERDIDO;
    sonidos.pausarMusica();
    sonidos.reproducir(SONIDO_DERROTA);
    soltarTeclas();
    escudo->apagar();
    hud.mostrarEscudo(tieneEscudo, 0, 0);
    hud.mostrarViento(0, 0, 0);
    hud.ocultarAlerta();
    hud.ocultarNivel();
    mostrarDatosEnHud();

    // El puntaje se guarda: el de los niveles en records.txt y el del arcade en arcade.txt
    QString textoPuntaje = "Puntaje: " + QString::number(puntaje);
    if(modoArcade){
        textoPuntaje += guardarResultadoArcade();
    } else {
        int puesto = archivos.guardarRecord(nombreJugador, puntaje, nivel.getNumero());
        if(puesto > 0){
            textoPuntaje += "  (puesto " + QString::number(puesto) + " en records)";
        }
    }
    // Las monedas recogidas se guardan aunque se pierda el nivel
    guardarMonedas();
    QString textoMonedas = "Monedas: " + QString::number(monedasGuardadas) + " (se gastan en SHOP)";

    QString mensaje = causa + "\n";
    mensaje += textoPuntaje + "\n";
    mensaje += textoMonedas + "\n\n";
    mensaje += textoBitacora() + "\n\n";
    mensaje += "ENTER: reintentar   ESC: menu";
    hud.mostrarMensaje(":/ui/banner_game_over_00.png", mensaje);
}

void Juego::ganar(){
    estado = GANADO;
    sonidos.pausarMusica();
    sonidos.reproducir(SONIDO_VICTORIA);
    soltarTeclas();
    escudo->apagar();
    hud.mostrarEscudo(tieneEscudo, 0, 0);

    int bono = calcularBono();
    puntaje += bono;
    hud.mostrarViento(0, 0, 0);
    hud.ocultarAlerta();
    hud.ocultarNivel();
    mostrarDatosEnHud();

    // Archivos: mejor tiempo del nivel, partida o record final, y monedas
    double tiempoUsado = tiempoLimite - tiempoRestante;
    bool esMejorTiempo = archivos.registrarTiempo(nivel.getNumero(), nombreJugador, tiempoUsado);
    QString siguientePaso = guardarProgreso();
    guardarMonedas();

    QString mensaje = "Rescataste a los " + QString::number(metaRescatados) + " civiles en ";
    mensaje += Hud::formatearTiempo(tiempoUsado) + "\n";
    if(esMejorTiempo){
        mensaje += "Nuevo mejor tiempo del nivel\n";
    }
    mensaje += "Bono +" + QString::number(bono) + "   Puntaje: " + QString::number(puntaje) + "\n";
    mensaje += "Monedas: " + QString::number(monedasGuardadas) + " (se gastan en SHOP)\n\n";
    mensaje += textoBitacora() + "\n\n";
    mensaje += siguientePaso;
    hud.mostrarMensaje(":/ui/banner_mission_complete_00.png", mensaje);
}

// Bono por terminar: 5 por cada segundo que sobro, 100 por vida y, con combustible, 1 por cada %
int Juego::calcularBono(){
    int segundosQueSobran = (int)tiempoRestante;
    int bonoTiempo = segundosQueSobran * 5;
    int bonoVidas = vidas * 100;
    int bonoCombustible = 0;
    if(nivel.getUsaCombustible()){
        bonoCombustible = (int)combustible;
    }
    return bonoTiempo + bonoVidas + bonoCombustible;
}

// Guarda la partida del arcade si es la mejor y devuelve el texto que va despues del puntaje:
// si fue record y, en el renglon de abajo, cuanto aguanto el jugador
QString Juego::guardarResultadoArcade(){
    bool esMejor = archivos.guardarArcade(nombreJugador, puntaje, tiempoJugado, etapa);
    QString texto = "";
    if(esMejor){
        texto += "  (nuevo record arcade)";
    }
    texto += "\nAguantaste " + Hud::formatearTiempo(tiempoJugado);
    texto += " y llegaste a la etapa " + QString::number(etapa);
    return texto;
}

// En el ultimo nivel guarda el record final; en los otros guarda la partida en el nivel que sigue.
// Devuelve el texto que dice que se puede hacer despues
QString Juego::guardarProgreso(){
    if(nivel.esUltimo()){
        int puesto = archivos.guardarRecord(nombreJugador, puntaje, nivel.getNumero());
        archivos.borrarPartida();
        QString texto = "Completaste los " + QString::number(cantidadNiveles) + " niveles!";
        if(puesto > 0){
            texto += "  Puesto " + QString::number(puesto) + " en records";
        }
        texto += "\nENTER: empezar de nuevo   ESC: menu";
        return texto;
    }

    // Se guarda la partida en el nivel que sigue, para poder continuarla desde el menu
    int siguienteNivel = nivel.getNumero() + 1;
    archivos.guardarPartida(nombreJugador, siguienteNivel, puntaje);
    archivos.desbloquearNivel(siguienteNivel);
    return "ENTER: siguiente nivel   ESC: menu";
}

// ENTER al terminar: si gano pasa al siguiente nivel (o vuelve al 1 despues del ultimo);
// si perdio, repite el mismo nivel
void Juego::continuar(){
    // En el arcade siempre se vuelve a empezar desde la etapa 1
    if(modoArcade){
        etapa = 1;
        nivel.cargarArcade(etapa);
        puntaje = 0;
        puntajeInicioNivel = 0;
        reiniciarPartida();
        sonidos.iniciarMusica();
        return;
    }
    if(estado == GANADO){
        if(nivel.esUltimo()){
            // Despues del ultimo nivel empieza una partida nueva
            nivel.cargar(1);
            puntaje = 0;
        } else {
            nivel.cargar(nivel.getNumero() + 1);
        }
    } else {
        // Al reintentar se pierde lo que se gano en el intento fallido
        puntaje = puntajeInicioNivel;
    }
    puntajeInicioNivel = puntaje;
    reiniciarPartida();
    sonidos.iniciarMusica();
}

// Lo que se cambio con M o N se guarda en opciones.txt, asi la pantalla AUDIO muestra lo mismo.
// Los volumenes no cambian en la partida: se dejan como estaban en el archivo
void Juego::guardarOpcionesAudio(){
    OpcionesAudio opciones = archivos.leerOpciones();
    opciones.musica = sonidos.getMusicaActiva();
    opciones.efectos = sonidos.getEfectosActivos();
    archivos.guardarOpciones(opciones);
}

// Teclas que sirven en cualquier momento (ESC, ENTER, M, N y P); las demas son de vuelo
void Juego::procesarTecla(int codigoTecla, bool estaPresionada){
    if(codigoTecla == Qt::Key_Escape && estaPresionada){
        emit salirAlMenu();
        return;
    }
    // ENTER solo sirve al ganar o perder
    if(codigoTecla == Qt::Key_Return && estaPresionada){
        if(estado == GANADO || estado == PERDIDO){
            continuar();
        }
        return;
    }
    // M y N apagan o prenden la musica y los efectos en cualquier momento de la partida
    if(codigoTecla == Qt::Key_M && estaPresionada){
        if(sonidos.alternarMusica()){
            hud.mostrarAlerta("MUSICA: SI", 1.2);
        } else {
            hud.mostrarAlerta("MUSICA: NO", 1.2);
        }
        guardarOpcionesAudio();
        return;
    }
    if(codigoTecla == Qt::Key_N && estaPresionada){
        if(sonidos.alternarEfectos()){
            hud.mostrarAlerta("SONIDOS: SI", 1.2);
        } else {
            hud.mostrarAlerta("SONIDOS: NO", 1.2);
        }
        guardarOpcionesAudio();
        return;
    }
    // P pausa o sigue, solo mientras se juega o ya esta en pausa
    if(codigoTecla == Qt::Key_P && estaPresionada){
        if(estado == JUGANDO || estado == PAUSADO){
            alternarPausa();
        }
        return;
    }

    // Las teclas de vuelo solo funcionan mientras se esta jugando
    if(estado == JUGANDO){
        procesarTeclaDeVuelo(codigoTecla, estaPresionada);
    }
}

// ESPACIO o ARRIBA suben, ABAJO baja mas rapido, IZQUIERDA y DERECHA mueven, X dispara y C prende el escudo
void Juego::procesarTeclaDeVuelo(int codigoTecla, bool estaPresionada){
    switch(codigoTecla){
        case Qt::Key_Space: {
            // Sube mientras este presionada cualquiera de las dos teclas de subir
            teclaEspacioPresionada = estaPresionada;
            bool subir = teclaEspacioPresionada || teclaFlechaArribaPresionada;
            helicoptero->setImpulso(subir);
            break;
        }
        case Qt::Key_Up: {
            teclaFlechaArribaPresionada = estaPresionada;
            bool subir = teclaEspacioPresionada || teclaFlechaArribaPresionada;
            helicoptero->setImpulso(subir);
            break;
        }
        case Qt::Key_Down: {
            helicoptero->setAbajo(estaPresionada);
            break;
        }
        case Qt::Key_Left: {
            helicoptero->setIzquierda(estaPresionada);
            break;
        }
        case Qt::Key_Right: {
            helicoptero->setDerecha(estaPresionada);
            break;
        }
        case Qt::Key_X: {
            if(estaPresionada){
                disparar();
            }
            break;
        }
        case Qt::Key_C: {
            if(estaPresionada){
                activarEscudo();
            }
            break;
        }
    }
}

// En pausa se detiene el QTimer, asi el mundo queda congelado
void Juego::alternarPausa(){
    if(estado == JUGANDO){
        estado = PAUSADO;
        soltarTeclas();
        temporizadorJuego.stop();
        sonidos.pausarMusica();
        hud.ocultarNivel();
        tiempoBannerNivel = 0;
        hud.mostrarMensaje(":/ui/btn_pause_00.png", "Juego en pausa\n\nP: continuar   ESC: menu");
    } else if(estado == PAUSADO){
        estado = JUGANDO;
        hud.ocultarMensaje();
        // Se toma la hora actual para que el tiempo en pausa no cuente como un cuadro
        nanosegundosAnteriores = relojEntreCuadros.nsecsElapsed();
        temporizadorJuego.start(16);
        sonidos.iniciarMusica();
    }
}

// Si la ventana pierde el foco en plena partida, se pausa sola
void Juego::pausar(){
    if(estado == JUGANDO){
        alternarPausa();
    }
}

// Apaga todas las teclas, por ejemplo cuando la ventana pierde el foco
void Juego::soltarTeclas(){
    teclaEspacioPresionada = false;
    teclaFlechaArribaPresionada = false;
    helicoptero->setImpulso(false);
    helicoptero->setAbajo(false);
    helicoptero->setIzquierda(false);
    helicoptero->setDerecha(false);
}
