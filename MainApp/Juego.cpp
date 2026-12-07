#include "Juego.h"
#include "Constantes.h"
#include <QRandomGenerator>
#include <cmath>

using namespace std;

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
    puntaje = puntajeInicial;
    puntajeInicioNivel = puntajeInicial;
    nivel.cargar(numeroNivel);
    // El helicoptero usa la skin que el jugador eligio en la ruleta (skins.txt)
    Garaje garaje = archivos.leerGaraje();
    helicoptero->cargarSkin(carpetasSkins[garaje.skinActual]);
    monedasGuardadas = garaje.monedas;
    monedasNivel = 0;
    reiniciarPartida();
    relojEntreCuadros.start();
    nanosegundosAnteriores = 0;
    temporizadorJuego.start(16);
    sonidos.detenerMusica();
    sonidos.iniciarMusica();
}

// El nombre que se escribio en el menu; se usa en los records y en la partida guardada
void Juego::setJugador(const QString &nombre){
    nombreJugador = GestorArchivos::limpiarNombre(nombre);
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
    fondo.cargar(nivel.getRutaFondo());

    // El hilo recibe el viento del nivel; mientras llega el primer calculo no hay viento
    emit configurarAmbiente(nivel.getVientoX(), nivel.getVientoY(), nivel.getTurbulencia(), nivel.getTieneArtilleria());
    vientoActualX = 0;
    vientoActualY = 0;
    helicoptero->setViento(0, 0);
    hud.mostrarViento(0, 0, 0);

    estado = JUGANDO;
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
    hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, nivel.getNumero(), puntaje);
    hud.mostrarCombustible(nivel.getUsaCombustible(), combustible);
    hud.mostrarMunicion(municion);
    hud.mostrarMonedas(monedasGuardadas + monedasNivel);
}

// Se ejecuta cada 16 ms aproximadamente
void Juego::actualizarCuadro(){
    // Se usan nanosegundos: con restart() en milisegundos enteros se perdia
    // la fraccion de cada cuadro y el cronometro se atrasaba cerca de un 3%
    qint64 nanosegundosActuales = relojEntreCuadros.nsecsElapsed();
    double segundosTranscurridos = (nanosegundosActuales - nanosegundosAnteriores) / 1000000000.0;
    nanosegundosAnteriores = nanosegundosActuales;

    // Si la ventana se congela un momento, se evita un salto muy grande
    if(segundosTranscurridos > 0.05){
        segundosTranscurridos = 0.05;
    }

    // El helicoptero se sigue actualizando al perder, para que se vea la caida
    helicoptero->actualizar(segundosTranscurridos);
    revisarLimites();

    if(estado != JUGANDO){
        // Al terminar el mundo se congela, pero las explosiones terminan de verse
        efectos.actualizar(segundosTranscurridos, 0);
        return;
    }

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
    revisarColisiones();
    revisarRecolectables();
    procesarDerribos();
    actualizarRescate(segundosTranscurridos);
    actualizarCombustible(segundosTranscurridos);
    soltarHumo(segundosTranscurridos);
    soltarCorrientes(segundosTranscurridos);

    if(estado == JUGANDO){
        tiempoRestante -= segundosTranscurridos;
        if(tiempoRestante <= 0){
            tiempoRestante = 0;
            perder("Se acabo el tiempo");
        }
    }

    hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, nivel.getNumero(), puntaje);
    // El radar del hilo secundario recibe donde esta el helicoptero (para la artilleria)
    emit radarActualizado(centroHelicopteroX(), centroHelicopteroY(), helicoptero->getVelocidadX(), helicoptero->getVelocidadY());

    // Si se perdio o se gano en este cuadro, el panel de viento se queda en calma
    if(estado == JUGANDO){
        hud.mostrarViento(vientoActualX, vientoActualY, segundosTranscurridos);
    }
    hud.mostrarCombustible(nivel.getUsaCombustible(), combustible);
    hud.mostrarMunicion(municion);
    hud.mostrarMonedas(monedasGuardadas + monedasNivel);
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

// Slot que recibe del hilo secundario el punto donde va a caer un disparo de artilleria
void Juego::recibirDisparoArtilleria(double objetivoX, double objetivoY){
    if(estado != JUGANDO){
        return;
    }
    // Se mantiene dentro de la zona de juego
    if(objetivoY < altoHud + 30){
        objetivoY = altoHud + 30;
    }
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

// El techo es la franja del HUD. El suelo es la calle, o el helipad si esta encima de uno
void Juego::revisarLimites(){
    if(helicoptero->y() < altoHud){
        helicoptero->tocarTecho(altoHud);
    }

    double superficie = alturaSuelo;
    bool sobreHelipad = puntoRescate != nullptr && puntoRescate->estaSobreHelipad(helicoptero);
    if(sobreHelipad){
        superficie = puntoRescate->getAlturaHelipad();
    }

    aterrizadoEnHelipad = false;
    if(helicoptero->y() + helicoptero->pixmap().height() > superficie){
        // Tolerancia de velocidad: si llega al suelo muy rapido, el golpe lo dana
        bool llegoMuyRapido = helicoptero->getVelocidadY() > velocidadAterrizajeSegura;
        if(estado == JUGANDO && llegoMuyRapido && !helicoptero->esInvulnerable()){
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
        // Nunca aparecen mas civiles de los que faltan, como maximo 3 por punto
        int cantidadCiviles = metaRescatados - rescatados;
        if(cantidadCiviles > 3){
            cantidadCiviles = 3;
        }
        puntoRescate = new PuntoRescate(this, anchoEscena + 20, cantidadCiviles);
        obstaculosDesdeRescate = 0;
        // Se deja espacio libre para que se pueda aterrizar sin chocar
        distanciaParaSiguiente = 700;
    } else {
        gestorObstaculos.crearObstaculo(nivel.getProbabilidadDron(), nivel.getProbabilidadHeli(), nivel.getNumero());
        obstaculosDesdeRescate++;
        distanciaParaSiguiente = QRandomGenerator::global()->bounded(nivel.getSeparacionMinima(),
                                                                     nivel.getSeparacionMaxima());
    }
}

// collidesWithItem compara la forma real de los sprites (solo los pixeles visibles)
void Juego::revisarColisiones(){
    if(helicoptero->esInvulnerable()){
        return;
    }

    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo != nullptr && !obstaculo->estaDerribado() && obstaculo->esPeligroso()
           && helicoptero->collidesWithItem(obstaculo)){
            // El dron se destruye al chocar; la torre y la casa se quedan
            if(obstaculo->esDestructible()){
                obstaculo->derribar(false);
            }
            recibirDanio(obstaculo->descripcionChoque());
            return;
        }
    }

    // Un misil que toca al helicoptero explota y quita una vida
    Misil *misilQueToca = misiles.buscarImpacto(helicoptero);
    if(misilQueToca != nullptr){
        misilQueToca->derribar(false);
        recibirDanio("Impacto de misil");
        return;
    }

    // La bala enemiga que toca al helicoptero se borra de su lista y quita una vida
    if(balasEnemigas.revisarImpactoCon(helicoptero)){
        recibirDanio("Impacto de bala enemiga");
    }
}

// Los drones y helicopteros enemigos que ya estan en pantalla, delante del jugador, le disparan
void Juego::dispararEnemigos(double segundosTranscurridos){
    double intervalo = nivel.getIntervaloDisparoEnemigo();
    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo == nullptr || !obstaculo->puedeDisparar() || obstaculo->estaDerribado()){
            continue;
        }
        bool enPantalla = obstaculo->x() + obstaculo->pixmap().width() < anchoEscena;
        bool estaDelante = obstaculo->x() > helicoptero->x() + helicoptero->pixmap().width();
        if(enPantalla && estaDelante && obstaculo->listoParaDisparar(segundosTranscurridos, intervalo)){
            crearBalaEnemiga(obstaculo);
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
    Proyectil *bala = new Proyectil(origenX, origenY, distanciaX / distancia * rapidez,
                                    distanciaY / distancia * rapidez, true);
    bala->setZValue(2);
    addItem(bala);
    balasEnemigas.insertar(bala);
}

// Mientras el helicoptero esta aterrizado en el helipad, sube un civil cada 0.8 segundos
void Juego::actualizarRescate(double segundosTranscurridos){
    if(estado != JUGANDO || !aterrizadoEnHelipad || puntoRescate == nullptr || !puntoRescate->tieneCiviles()){
        tiempoAbordaje = 0;
        return;
    }

    tiempoAbordaje += segundosTranscurridos;
    if(tiempoAbordaje >= 0.8){
        tiempoAbordaje = 0;
        puntoRescate->subirCivil();
        rescatados++;
        puntaje += 100;
        efectos.crear(BRILLO, centroHelicopteroX(), helicoptero->y());
        sonidos.reproducir(SONIDO_RESCATE);
        registrarEvento("Civil rescatado");
        if(rescatados >= metaRescatados){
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
    if(nivel.getUsaCombustible() && (tocaCombustible || combustible < 50)){
        tipo = COMBUSTIBLE;
    }
    tocaCombustible = !tocaCombustible;
    double alturaY = QRandomGenerator::global()->bounded(altoHud + 50, 380);
    recolectables.crear(tipo, anchoEscena + 30, alturaY);
}

// El helicoptero recoge lo que toca mientras vuela
void Juego::revisarRecolectables(){
    if(estado != JUGANDO || helicoptero->estaDestruido()){
        return;
    }
    TipoRecolectable tipo = COMBUSTIBLE;
    while(recolectables.recoger(helicoptero, tipo)){
        efectos.crear(BRILLO, centroHelicopteroX(), centroHelicopteroY());
        if(tipo == COMBUSTIBLE){
            // Repostaje en el aire: cada bidon llena 35% del tanque
            combustible += 35;
            if(combustible > 100){
                combustible = 100;
            }
            helicoptero->setSinCombustible(false);
            registrarEvento("Repostaje en el aire");
            sonidos.reproducir(SONIDO_REPOSTAJE);
        } else if(tipo == MUNICION){
            municion += balasPorCaja;
            if(municion > municionMaxima){
                municion = municionMaxima;
            }
            sonidos.reproducir(SONIDO_RECARGA);
        } else {
            monedasNivel++;
            sonidos.reproducir(SONIDO_MONEDA);
        }
    }
}

// Al derribar un enemigo caen monedas en fila, centradas donde exploto
void Juego::soltarMonedas(double centroX, double centroY, int cantidad){
    for(int i = 0; i < cantidad; i++){
        double desplazamiento = (i - (cantidad - 1) / 2.0) * 28;
        recolectables.crear(MONEDA, centroX + desplazamiento, centroY);
    }
}

// Suma a skins.txt las monedas recogidas desde la ultima vez (se gastan en la ruleta)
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
    if(!nivel.getUsaCombustible() || estado != JUGANDO){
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
    if(tiempoDesdeDisparo < 0.25 || helicoptero->estaDestruido()){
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

// Guarda el evento en la pila con el tiempo de juego en que ocurrio
void Juego::registrarEvento(const QString &descripcion){
    QString momento = Hud::formatearTiempo(tiempoLimite - tiempoRestante);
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

// Los obstaculos derribados (por una bala o por un choque) explotan y se liberan
void Juego::procesarDerribos(){
    for(int i = 0; i < gestorObstaculos.getCapacidad(); i++){
        Obstaculo *obstaculo = gestorObstaculos.getObstaculo(i);
        if(obstaculo != nullptr && obstaculo->estaDerribado()){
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

    misiles.actualizar(segundosTranscurridos, avance, centroHelicopteroX(), centroHelicopteroY());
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

// Con viento horizontal cruzan corrientes de aire; mas fuerte el viento, mas seguido aparecen
void Juego::soltarCorrientes(double segundosTranscurridos){
    int fuerza = Hud::fuerzaViento(vientoActualX, vientoActualY);
    if(fuerza == 0 || (vientoActualX <= 10 && vientoActualX >= -10)){
        return;
    }
    tiempoCorriente -= segundosTranscurridos;
    if(tiempoCorriente > 0){
        return;
    }
    tiempoCorriente = 0.9 / fuerza;
    double posicionX = QRandomGenerator::global()->bounded(100, anchoEscena - 100);
    double posicionY = QRandomGenerator::global()->bounded(altoHud + 60, (int)alturaSuelo - 80);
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
    hud.mostrarViento(0, 0, 0);
    hud.ocultarAlerta();
    hud.ocultarNivel();
    hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, nivel.getNumero(), puntaje);

    // El puntaje de esta partida se guarda en records.txt
    int puesto = archivos.guardarRecord(nombreJugador, puntaje, nivel.getNumero());
    QString textoPuntaje = "Puntaje: " + QString::number(puntaje);
    if(puesto > 0){
        textoPuntaje += "  (puesto " + QString::number(puesto) + " en records)";
    }
    // Las monedas recogidas se guardan aunque se pierda el nivel
    guardarMonedas();
    QString textoMonedas = "Monedas: " + QString::number(monedasGuardadas) + " (se usan en la RULETA)";
    hud.mostrarMensaje(":/ui/banner_game_over_00.png",
                       causa + "\n" + textoPuntaje + "\n" + textoMonedas + "\n\n" + textoBitacora()
                       + "\n\nENTER: reintentar   ESC: menu");
}

void Juego::ganar(){
    estado = GANADO;
    sonidos.pausarMusica();
    sonidos.reproducir(SONIDO_VICTORIA);
    soltarTeclas();

    // Bono por terminar: lo que sobro de tiempo, vidas y combustible
    int bonoTiempo = (int)tiempoRestante * 5;
    int bonoVidas = vidas * 100;
    int bonoCombustible = 0;
    if(nivel.getUsaCombustible()){
        bonoCombustible = (int)combustible;
    }
    puntaje += bonoTiempo + bonoVidas + bonoCombustible;
    hud.mostrarViento(0, 0, 0);
    hud.ocultarAlerta();
    hud.ocultarNivel();
    hud.actualizar(vidas, rescatados, metaRescatados, tiempoRestante, nivel.getNumero(), puntaje);

    // Archivos: mejor tiempo del nivel y, segun el caso, partida guardada o record final
    double tiempoUsado = tiempoLimite - tiempoRestante;
    QString textoTiempo = "";
    if(archivos.registrarTiempo(nivel.getNumero(), nombreJugador, tiempoUsado)){
        textoTiempo = "Nuevo mejor tiempo del nivel\n";
    }

    QString siguientePaso = "ENTER: siguiente nivel   ESC: menu";
    if(nivel.esUltimo()){
        int puesto = archivos.guardarRecord(nombreJugador, puntaje, nivel.getNumero());
        archivos.borrarPartida();
        siguientePaso = "Completaste los " + QString::number(cantidadNiveles) + " niveles!";
        if(puesto > 0){
            siguientePaso += "  Puesto " + QString::number(puesto) + " en records";
        }
        siguientePaso += "\nENTER: empezar de nuevo   ESC: menu";
    } else {
        // Se guarda la partida en el nivel que sigue, para poder continuarla desde el menu
        archivos.guardarPartida(nombreJugador, nivel.getNumero() + 1, puntaje);
        archivos.desbloquearNivel(nivel.getNumero() + 1);
    }
    guardarMonedas();
    hud.mostrarMensaje(":/ui/banner_mission_complete_00.png",
                       "Rescataste a los " + QString::number(metaRescatados) + " civiles en "
                       + Hud::formatearTiempo(tiempoUsado) + "\n" + textoTiempo
                       + "Bono +" + QString::number(bonoTiempo + bonoVidas + bonoCombustible)
                       + "   Puntaje: " + QString::number(puntaje) + "\n"
                       + "Monedas: " + QString::number(monedasGuardadas) + " (se usan en la RULETA)\n\n"
                       + textoBitacora() + "\n\n" + siguientePaso);
}

// ENTER al terminar: si gano pasa al siguiente nivel (o vuelve al 1 despues del ultimo);
// si perdio, repite el mismo nivel
void Juego::continuar(){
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

void Juego::procesarTecla(int codigoTecla, bool estaPresionada){
    if(codigoTecla == Qt::Key_Escape && estaPresionada){
        emit salirAlMenu();
        return;
    }
    if(codigoTecla == Qt::Key_Return && estaPresionada && (estado == GANADO || estado == PERDIDO)){
        continuar();
        return;
    }
    // M y N apagan o prenden la musica y los efectos en cualquier momento de la partida
    if(codigoTecla == Qt::Key_M && estaPresionada){
        if(sonidos.alternarMusica()){
            hud.mostrarAlerta("MUSICA: SI", 1.2);
        } else {
            hud.mostrarAlerta("MUSICA: NO", 1.2);
        }
        return;
    }
    if(codigoTecla == Qt::Key_N && estaPresionada){
        if(sonidos.alternarEfectos()){
            hud.mostrarAlerta("SONIDOS: SI", 1.2);
        } else {
            hud.mostrarAlerta("SONIDOS: NO", 1.2);
        }
        return;
    }
    if(codigoTecla == Qt::Key_P && estaPresionada && (estado == JUGANDO || estado == PAUSADO)){
        alternarPausa();
        return;
    }

    // Las teclas de vuelo solo funcionan mientras se esta jugando
    if(estado != JUGANDO){
        return;
    }

    switch(codigoTecla){
        case Qt::Key_Space: {
            teclaEspacioPresionada = estaPresionada;
            helicoptero->setImpulso(teclaEspacioPresionada || teclaFlechaArribaPresionada);
            break;
        }
        case Qt::Key_Up: {
            teclaFlechaArribaPresionada = estaPresionada;
            helicoptero->setImpulso(teclaEspacioPresionada || teclaFlechaArribaPresionada);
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
