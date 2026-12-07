#include "Sonidos.h"
#include <QUrl>

using namespace std;

Sonidos::Sonidos(){
    // Mismo orden que el enum TipoSonido
    const char *nombres[cantidadSonidos] = { "disparo", "explosion", "golpe", "rescate",
                                             "repostaje", "alarma", "victoria", "derrota", "recarga", "moneda" };
    for(int i = 0; i < cantidadSonidos; i++){
        efectos[i].setSource(QUrl(QString("qrc:/sonidos/") + nombres[i] + ".wav"));
        efectos[i].setVolume(0.45);
    }

    musica.setAudioOutput(&salidaMusica);
    musica.setSource(QUrl("qrc:/sonidos/musica.wav"));
    musica.setLoops(QMediaPlayer::Infinite);
    salidaMusica.setVolume(0.3);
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

// Al salir al menu la musica vuelve al principio
void Sonidos::detenerMusica(){
    musica.stop();
}

// Tecla M. Devuelve si la musica quedo encendida
bool Sonidos::alternarMusica(){
    musicaActiva = !musicaActiva;
    if(musicaActiva){
        musica.play();
    } else {
        musica.pause();
    }
    return musicaActiva;
}

// Tecla N. Devuelve si los efectos quedaron encendidos
bool Sonidos::alternarEfectos(){
    efectosActivos = !efectosActivos;
    return efectosActivos;
}
