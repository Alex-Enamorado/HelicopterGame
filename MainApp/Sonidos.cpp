#include "Sonidos.h"
#include "Constantes.h"
#include <QUrl>

using namespace std;

Sonidos::Sonidos(){
    // cargar sonidos
    efectos[SONIDO_DISPARO].setSource(QUrl("qrc:/sonidos/disparo.wav"));
    efectos[SONIDO_EXPLOSION].setSource(QUrl("qrc:/sonidos/explosion.wav"));
    efectos[SONIDO_GOLPE].setSource(QUrl("qrc:/sonidos/golpe.wav"));
    efectos[SONIDO_RESCATE].setSource(QUrl("qrc:/sonidos/rescate.wav"));
    efectos[SONIDO_REPOSTAJE].setSource(QUrl("qrc:/sonidos/repostaje.wav"));
    efectos[SONIDO_ALARMA].setSource(QUrl("qrc:/sonidos/alarma.wav"));
    efectos[SONIDO_VICTORIA].setSource(QUrl("qrc:/sonidos/victoria.wav"));
    efectos[SONIDO_DERROTA].setSource(QUrl("qrc:/sonidos/derrota.wav"));
    efectos[SONIDO_RECARGA].setSource(QUrl("qrc:/sonidos/recarga.wav"));
    efectos[SONIDO_MONEDA].setSource(QUrl("qrc:/sonidos/moneda.wav"));
    setVolumenEfectos(volumenInicial);

    musica.setAudioOutput(&salidaMusica);
    musica.setSource(QUrl("qrc:/sonidos/musica.wav"));
    musica.setLoops(QMediaPlayer::Infinite);
    setVolumenMusica(volumenInicial);
}

void Sonidos::reproducir(TipoSonido tipo){
    if(efectosActivos){
        efectos[tipo].play();
    }
}

void Sonidos::iniciarMusica(){
    if(musicaActiva){
        musica.play();
    }
}

void Sonidos::pausarMusica(){
    musica.pause();
}

// parar musica
void Sonidos::detenerMusica(){
    musica.stop();
}

// tecla M
bool Sonidos::alternarMusica(){
    musicaActiva = !musicaActiva;
    if(musicaActiva){
        musica.play();
    } else {
        musica.pause();
    }
    return musicaActiva;
}

// tecla N
bool Sonidos::alternarEfectos(){
    efectosActivos = !efectosActivos;
    return efectosActivos;
}

// setters
void Sonidos::setMusicaActiva(bool activa){
    musicaActiva = activa;
}

void Sonidos::setEfectosActivos(bool activos){
    efectosActivos = activos;
}

bool Sonidos::getMusicaActiva() const{
    return musicaActiva;
}

bool Sonidos::getEfectosActivos() const{
    return efectosActivos;
}

// volumen
void Sonidos::setVolumenMusica(int rayitas){
    double volumen = rayitas * volumenMusicaPorRayita;
    salidaMusica.setVolume(volumen);
}

void Sonidos::setVolumenEfectos(int rayitas){
    double volumen = rayitas * volumenEfectosPorRayita;
    for(int i = 0; i < cantidadSonidos; i++){
        efectos[i].setVolume(volumen);
    }
}
