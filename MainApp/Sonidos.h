#ifndef SONIDOS_H
#define SONIDOS_H
#include <QSoundEffect>
#include <QMediaPlayer>
#include <QAudioOutput>

enum TipoSonido { SONIDO_DISPARO, SONIDO_EXPLOSION, SONIDO_GOLPE, SONIDO_RESCATE,
                  SONIDO_REPOSTAJE, SONIDO_ALARMA, SONIDO_VICTORIA, SONIDO_DERROTA, SONIDO_RECARGA,
                  SONIDO_MONEDA };
const int cantidadSonidos = 10;   // cantidad

// sonidos
class Sonidos{
    public:
        Sonidos();

        void reproducir(TipoSonido tipo);
        void iniciarMusica();
        void pausarMusica();
        void detenerMusica();
        bool alternarMusica();
        bool alternarEfectos();
        void setMusicaActiva(bool activa);
        void setEfectosActivos(bool activos);
        bool getMusicaActiva() const;
        bool getEfectosActivos() const;
        void setVolumenMusica(int rayitas);
        void setVolumenEfectos(int rayitas);

    private:
        QSoundEffect efectos[cantidadSonidos];   // efectos
        // orden importa
        QAudioOutput salidaMusica;
        QMediaPlayer musica;
        bool musicaActiva = true;
        bool efectosActivos = true;
};

#endif
