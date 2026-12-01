#ifndef FONDO_H
#define FONDO_H
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QString>

// Fondo del nivel: dos copias de la misma imagen que se desplazan juntas
class Fondo{
    public:
        Fondo(QGraphicsScene *escena);

        void cargar(const QString &rutaImagen);
        void desplazar(double distancia);

    private:
        void acomodarPartes();

        // La escena es la duena de estos items y los borra al final
        QGraphicsPixmapItem *primeraParte;
        QGraphicsPixmapItem *segundaParte;
        double anchoImagen = 0;
        double posicionX = 0;
};

#endif
