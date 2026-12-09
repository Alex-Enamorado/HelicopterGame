#ifndef FONDO_H
#define FONDO_H
#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QString>

// fondo
class Fondo{
    public:
        Fondo(QGraphicsScene *escena);

        void cargar(const QString &rutaImagen);
        void desplazar(double distancia);

    private:
        void acomodarPartes();

        // partes
        QGraphicsPixmapItem *primeraParte;
        QGraphicsPixmapItem *segundaParte;
        double anchoImagen = 0;
        double posicionX = 0;
};

#endif
