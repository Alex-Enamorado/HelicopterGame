#include "Juego.h"
#include "Constantes.h"
#include <QRandomGenerator>
#include <cmath>

using namespace std;

// constructor
Juego::Juego(QObject *objetoPadre)
    : QGraphicsScene(0, 0, anchoEscena, altoEscena, objetoPadre),
      fondo(this), gestorObstaculos(this), efectos(this), recolectables(this), hud(this){
    // sin indice
    setItemIndexMethod(QGraphicsScene::NoIndex);
    // color hud
    setBackgroundBrush(QColor(16, 24, 56));

    // crear helicoptero
    helicoptero = new Helicoptero();
    helicoptero->setZValue(3);
    addItem(helicoptero);
    // escudo hijo
    escudo = new Escudo(helicoptero);

    connect(&temporizadorJuego, &QTimer::timeout, this, &Juego::actualizarCuadro);

    // hilo secundario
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

// destructor
Juego::~Juego(){
    // parar hilo
    hiloAmbiente.quit();
    hiloAmbiente.wait();
    borrarPuntoRescate();
    // guardar monedas
    guardarMonedas();
}

void Juego::iniciar(int numeroNivel, int puntajeInicial){
    modoArcade = false;
    puntaje = puntajeInicial;
    puntajeInicioNivel = puntajeInicial;
    nivel.cargar(numeroNivel);
    empezar();
}

// modo arcade
void Juego::iniciarArcade(){
    modoArcade = true;
    puntaje = 0;
    puntajeInicioNivel = 0;
    etapa = 1;
    nivel.cargarArcade(etapa);
    empezar();
}

// empezar partida
void Juego::empezar(){
    // cargar skin
    Garaje garaje = archivos.leerGaraje();
    helicoptero->cargarSkin(carpetasSkins[garaje.skinActual]);
    // mejoras
    tieneArma = garaje.tieneMejora[mejoraArma];
    tieneEscudo = garaje.tieneMejora[mejoraEscudo];
    monedasGuardadas = garaje.monedas;
    monedasNivel = 0;
    // opciones audio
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

// nombre jugador
void Juego::setJugador(const QString &nombre){
    nombreJugador = nombre;
    archivos.setUsuario(nombre);
}

void Juego::detener(){
    temporizadorJuego.stop();
    guardarMonedas();
    sonidos.detenerMusica();
}

// reiniciar nivel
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
    // en el suelo
    helicoptero->reiniciar(150, 0);
    helicoptero->aterrizar(alturaSuelo);
    escudo->apagar();
    fondo.cargar(nivel.getRutaFondo());
    // apuntar misiles
    guiaMisilesX = centroHelicopteroX();
    guiaMisilesY = centroHelicopteroY();

    // mandar viento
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

// bucle principal
void Juego::actualizarCuadro(){
    double segundosTranscurridos = calcularTiempoDelCuadro();

    // animar caida
    helicoptero->actualizar(segundosTranscurridos);
    revisarLimites();

    if(estado != JUGANDO){
        // terminar explosiones
        efectos.actualizar(segundosTranscurridos, 0);
        return;
    }

    moverMundo(segundosTranscurridos);
    escudo->actualizar(segundosTranscurridos);
    revisarReglas(segundosTranscurridos);
    actualizarTiempoLimite(segundosTranscurridos);

    // mandar al radar
    double velocidadX = helicoptero->getVelocidadX();
    double velocidadY = helicoptero->getVelocidadY();
    emit radarActualizado(centroHelicopteroX(), centroHelicopteroY(), velocidadX, velocidadY);

    actualizarHud(segundosTranscurridos);
}

// delta tiempo
double Juego::calcularTiempoDelCuadro(){
    qint64 nanosegundosActuales = relojEntreCuadros.nsecsElapsed();
    qint64 nanosegundosPasados = nanosegundosActuales - nanosegundosAnteriores;
    nanosegundosAnteriores = nanosegundosActuales;
    double segundosTranscurridos = nanosegundosPasados / 1000000000.0;

    // evitar saltos
    if(segundosTranscurridos > 0.05){
        segundosTranscurridos = 0.05;
    }
    return segundosTranscurridos;
}

// mover todo
void Juego::moverMundo(double segundosTranscurridos){
    // esconder cartel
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
        // se paso
        if(puntoRescate->salioDePantalla()){
            borrarPuntoRescate();
        }
    }

    generarElementos(avance);
    generarRecolectables(avance);
}

// revisar reglas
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

// tiempo limite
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

// subir etapa
void Juego::actualizarEtapa(double segundosTranscurridos){
    tiempoJugado += segundosTranscurridos;
    // nivel 3 infinito
    if(etapa >= cantidadNiveles){
        return;
    }
    double finDeEtapa = etapa * segundosPorEtapa;
    if(tiempoJugado < finDeEtapa){
        return;
    }

    etapa++;
    puntaje += bonoEtapa;
    nivel.cargarArcade(etapa);
    fondo.cargar(nivel.getRutaFondo());
    emit configurarAmbiente(nivel.getVientoX(), nivel.getVientoY(), nivel.getTurbulencia(), nivel.getTieneArtilleria());
    // llenar tanque
    combustible = 100;
    helicoptero->setSinCombustible(false);
    tiempoParaOleada = nivel.getIntervaloOleada();

    hud.mostrarNivel(nivel.getRutaBanner(), nivel.getNombre());
    tiempoBannerNivel = 2.5;
    registrarEvento("Etapa " + QString::number(etapa));
    sonidos.reproducir(SONIDO_VICTORIA);
}

// datos hud
void Juego::mostrarDatosEnHud(){
    if(modoArcade){
        hud.actualizar(vidas, rescatados, 0, tiempoJugado, etapa, puntaje);
    } else {
        hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, nivel.getNumero(), puntaje);
    }
}

// actualizar hud
void Juego::actualizarHud(double segundosTranscurridos){
    mostrarDatosEnHud();
    // calma
    if(estado == JUGANDO){
        hud.mostrarViento(vientoActualX, vientoActualY, segundosTranscurridos);
    }
    hud.mostrarCombustible(nivel.getUsaCombustible(), combustible);
    hud.mostrarMunicion(municion);
    hud.mostrarMonedas(monedasGuardadas + monedasNivel);
    hud.mostrarEscudo(tieneEscudo, escudo->getTiempoActivo(), escudo->getTiempoRecarga());
    hud.actualizarAlerta(segundosTranscurridos);
}

// slot viento
void Juego::recibirViento(double vientoX, double vientoY){
    vientoActualX = vientoX;
    vientoActualY = vientoY;
    if(estado == JUGANDO){
        helicoptero->setViento(vientoX, vientoY);
    } else {
        helicoptero->setViento(0, 0);
    }
}

// slot artilleria
void Juego::recibirDisparoArtilleria(double objetivoX, double objetivoY){
    if(estado != JUGANDO){
        return;
    }
    // limite techo
    double limiteArriba = altoHud + 30;
    if(objetivoY < limiteArriba){
        double sePaso = limiteArriba - objetivoY;
        objetivoY = limiteArriba + sePaso;
    }
    // dentro del mapa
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

// slot misiles
void Juego::recibirGuiaMisiles(double objetivoX, double objetivoY){
    guiaMisilesX = objetivoX;
    guiaMisilesY = objetivoY;
}

// techo y suelo
void Juego::revisarLimites(){
    revisarTecho();
    revisarSuelo();
}

// techo
void Juego::revisarTecho(){
    if(helicoptero->y() < altoHud){
        // choque techo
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
            // tolerancia cero
            if(nivel.getToleranciaCero()){
                vidas = 1;
                recibirDanio("Choque con el techo (tolerancia cero)");
            } else {
                recibirDanio("Choque con el techo");
            }
        }
        helicoptero->tocarTecho(altoHud);
    }
}

// suelo o helipad
void Juego::revisarSuelo(){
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
        // aterrizaje brusco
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
            // tolerancia cero
            if(nivel.getToleranciaCero()){
                vidas = 1;
                recibirDanio("Aterrizaje brusco (tolerancia cero)");
            } else {
                recibirDanio("Aterrizaje brusco");
            }
        }
        // polvo
        if(estado == JUGANDO && helicoptero->getVelocidadY() > 120){
            efectos.crear(POLVO, centroHelicopteroX(), superficie);
        }
        helicoptero->aterrizar(superficie);
        aterrizadoEnHelipad = sobreHelipad;
        // sin gasolina
        if(estado == JUGANDO && combustible <= 0){
            perder("Se acabo el combustible");
        }
    }
}

// mover camara
double Juego::moverCamara(){
    double avance = 0;
    if(helicoptero->x() > limiteCamara){
        avance = helicoptero->x() - limiteCamara;
        helicoptero->setX(limiteCamara);
    }
    return avance;
}

// generar cosas
void Juego::generarElementos(double avance){
    distanciaParaSiguiente -= avance;
    if(distanciaParaSiguiente > 0){
        return;
    }

    // punto rescate
    if(puntoRescate == nullptr && obstaculosDesdeRescate >= 2){
        // max 3 civiles
        int cantidadCiviles = 3;
        if(!modoArcade){
            int faltan = metaRescatados - rescatados;
            if(faltan < cantidadCiviles){
                cantidadCiviles = faltan;
            }
        }
        puntoRescate = new PuntoRescate(this, anchoEscena + 20, cantidadCiviles);
        obstaculosDesdeRescate = 0;
        // espacio libre
        distanciaParaSiguiente = 700;
    } else {
        gestorObstaculos.crearObstaculo(nivel.getProbabilidadDron(), nivel.getProbabilidadHeli(), nivel.getNumero());
        obstaculosDesdeRescate++;
        // distancia random
        int separacionMinima = nivel.getSeparacionMinima();
        int separacionMaxima = nivel.getSeparacionMaxima();
        distanciaParaSiguiente = QRandomGenerator::global()->bounded(separacionMinima, separacionMaxima);
    }
}

// colisiones
void Juego::revisarColisiones(){
    if(helicoptero->esInvulnerable()){
        return;
    }

    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        // ignorar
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
            // dron se destruye
            if(obstaculo->esDestructible()){
                obstaculo->derribar(false);
            }
            // granada explota
            if(obstaculo->esGranada()){
                obstaculo->explotar();
            }
            recibirImpacto(obstaculo->descripcionChoque());
            return;
        }
    }

    // choque misil
    Misil *misilQueToca = misiles.buscarImpacto(helicoptero);
    if(misilQueToca != nullptr){
        misilQueToca->derribar(false);
        recibirImpacto("Impacto de misil");
        return;
    }

    // bala enemiga
    if(balasEnemigas.revisarImpactoCon(helicoptero)){
        recibirImpacto("Impacto de bala enemiga");
    }
}

// disparo enemigo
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
        // contar tiempo
        if(enPantalla && estaDelante){
            if(obstaculo->listoParaDisparar(segundosTranscurridos, intervalo)){
                crearBalaEnemiga(obstaculo);
            }
        }
    }
}

// bala enemiga
void Juego::crearBalaEnemiga(Obstaculo *tirador){
    double origenX = tirador->x() + tirador->pixmap().width() / 2.0;
    double origenY = tirador->y() + tirador->pixmap().height() / 2.0;
    double distanciaX = centroHelicopteroX() - origenX;
    double distanciaY = centroHelicopteroY() - origenY;
    double distancia = sqrt(distanciaX * distanciaX + distanciaY * distanciaY);
    if(distancia < 1){
        return;
    }
    // rapidez fija
    double rapidez = 260;
    double velocidadX = distanciaX / distancia * rapidez;
    double velocidadY = distanciaY / distancia * rapidez;
    Proyectil *bala = new Proyectil(origenX, origenY, velocidadX, velocidadY, true);
    bala->setZValue(2);
    addItem(bala);
    balasEnemigas.insertar(bala);
}

// subir civiles
void Juego::actualizarRescate(double segundosTranscurridos){
    // se puede subir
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
        // moneda
        monedasNivel += monedasPorRescate;
        efectos.crear(BRILLO, centroHelicopteroX(), helicoptero->y());
        sonidos.reproducir(SONIDO_RESCATE);
        registrarEvento("Civil rescatado");
        // meta cumplida
        if(!modoArcade && rescatados >= metaRescatados){
            ganar();
        }
    }
}

void Juego::borrarPuntoRescate(){
    delete puntoRescate;
    puntoRescate = nullptr;
}

// generar recolectables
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
    // alternar
    tocaCombustible = !tocaCombustible;
    double alturaY = QRandomGenerator::global()->bounded(altoHud + 50, 380);
    recolectables.crear(tipo, anchoEscena + 30, alturaY);
}

// recoger cosas
void Juego::revisarRecolectables(){
    if(estado != JUGANDO){
        return;
    }
    if(helicoptero->estaDestruido()){
        return;
    }
    // repetir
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

// repostar
void Juego::recogerCombustible(){
    combustible += 35;
    if(combustible > 100){
        combustible = 100;
    }
    helicoptero->setSinCombustible(false);
    registrarEvento("Repostaje en el aire");
    sonidos.reproducir(SONIDO_REPOSTAJE);
}

// recargar balas
void Juego::recogerMunicion(){
    municion += balasPorCaja;
    if(municion > municionMaxima){
        municion = municionMaxima;
    }
    sonidos.reproducir(SONIDO_RECARGA);
}

// sumar moneda
void Juego::recogerMoneda(){
    monedasNivel++;
    sonidos.reproducir(SONIDO_MONEDA);
}

// soltar monedas
void Juego::soltarMonedas(double centroX, double centroY, int cantidad){
    double anchoFila = (cantidad - 1) * 28;
    double primeraX = centroX - anchoFila / 2.0;
    for(int i = 0; i < cantidad; i++){
        recolectables.crear(MONEDA, primeraX + i * 28, centroY);
    }
}

// guardar monedas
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

// gastar gasolina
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

// disparar
void Juego::disparar(){
    // sin arma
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

// activar escudo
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

// guardar evento
void Juego::registrarEvento(const QString &descripcion){
    // tiempo jugado
    double segundos = tiempoLimite - tiempoRestante;
    if(modoArcade){
        segundos = tiempoJugado;
    }
    QString momento = Hud::formatearTiempo(segundos);
    bitacora.apilar("[" + momento + "] " + descripcion);
}

// bitacora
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

// recibir golpe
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

// derribos
void Juego::procesarDerribos(){
    procesarObstaculosDerribados();
    procesarMisilesDerribados();
}

// obstaculos derribados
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

// misiles derribados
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

// oleadas
void Juego::actualizarMisiles(double segundosTranscurridos, double avance){
    if(nivel.getMisilesPorOleada() > 0){
        tiempoParaOleada -= segundosTranscurridos;
        if(tiempoParaOleada <= 0){
            tiempoParaOleada = nivel.getIntervaloOleada();
            misilesPorLanzar = nivel.getMisilesPorOleada();
            tiempoEntreMisiles = 1.0;   // 1 seg aviso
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

    // guiar misiles
    misiles.actualizar(segundosTranscurridos, avance, guiaMisilesX, guiaMisilesY);
}

// lanzar misil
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

// humo danado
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

// estela granadas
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
        // cola granada
        double colaX = obstaculo->x() + obstaculo->pixmap().width() / 2.0;
        double colaY = obstaculo->y() + obstaculo->pixmap().height();
        efectos.crear(HUMO, colaX, colaY);
    }
}

// corrientes viento
void Juego::soltarCorrientes(double segundosTranscurridos){
    int fuerza = Hud::fuerzaViento(vientoActualX, vientoActualY);
    if(fuerza == 0){
        return;
    }
    // viento de lado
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

    // guardar puntaje
    QString textoPuntaje = "Puntaje: " + QString::number(puntaje);
    if(modoArcade){
        textoPuntaje += guardarResultadoArcade();
    } else {
        int puesto = archivos.guardarRecord(nombreJugador, puntaje, nivel.getNumero());
        if(puesto > 0){
            textoPuntaje += "  (puesto " + QString::number(puesto) + " en records)";
        }
    }
    // guardar monedas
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

    // guardar todo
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

// calcular bono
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

// resultado arcade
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

// guardar progreso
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

    // siguiente nivel
    int siguienteNivel = nivel.getNumero() + 1;
    archivos.guardarPartida(nombreJugador, siguienteNivel, puntaje);
    archivos.desbloquearNivel(siguienteNivel);
    return "ENTER: siguiente nivel   ESC: menu";
}

// continuar
void Juego::continuar(){
    // arcade otra vez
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
            // volver al 1
            nivel.cargar(1);
            puntaje = 0;
        } else {
            nivel.cargar(nivel.getNumero() + 1);
        }
    } else {
        // reiniciar puntaje
        puntaje = puntajeInicioNivel;
    }
    puntajeInicioNivel = puntaje;
    reiniciarPartida();
    sonidos.iniciarMusica();
}

// guardar audio
void Juego::guardarOpcionesAudio(){
    OpcionesAudio opciones = archivos.leerOpciones();
    opciones.musica = sonidos.getMusicaActiva();
    opciones.efectos = sonidos.getEfectosActivos();
    archivos.guardarOpciones(opciones);
}

// teclas generales
void Juego::procesarTecla(int codigoTecla, bool estaPresionada){
    if(codigoTecla == Qt::Key_Escape && estaPresionada){
        emit salirAlMenu();
        return;
    }
    // enter
    if(codigoTecla == Qt::Key_Return && estaPresionada){
        if(estado == GANADO || estado == PERDIDO){
            continuar();
        }
        return;
    }
    // musica y sonido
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
    // pausa
    if(codigoTecla == Qt::Key_P && estaPresionada){
        if(estado == JUGANDO || estado == PAUSADO){
            alternarPausa();
        }
        return;
    }

    // teclas de vuelo
    if(estado == JUGANDO){
        procesarTeclaDeVuelo(codigoTecla, estaPresionada);
    }
}

// controles
void Juego::procesarTeclaDeVuelo(int codigoTecla, bool estaPresionada){
    switch(codigoTecla){
        case Qt::Key_Space: {
            // subir
            teclaEspacioPresionada = estaPresionada;
            bool subir = false;
            if(teclaEspacioPresionada){
                subir = true;
            }
            if(teclaFlechaArribaPresionada){
                subir = true;
            }
            helicoptero->setImpulso(subir);
            break;
        }
        case Qt::Key_Up: {
            teclaFlechaArribaPresionada = estaPresionada;
            bool subir = false;
            if(teclaEspacioPresionada){
                subir = true;
            }
            if(teclaFlechaArribaPresionada){
                subir = true;
            }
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

// pausar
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
        // reiniciar reloj
        nanosegundosAnteriores = relojEntreCuadros.nsecsElapsed();
        temporizadorJuego.start(16);
        sonidos.iniciarMusica();
    }
}

// pausa sola
void Juego::pausar(){
    if(estado == JUGANDO){
        alternarPausa();
    }
}

// soltar teclas
void Juego::soltarTeclas(){
    teclaEspacioPresionada = false;
    teclaFlechaArribaPresionada = false;
    helicoptero->setImpulso(false);
    helicoptero->setAbajo(false);
    helicoptero->setIzquierda(false);
    helicoptero->setDerecha(false);
}
