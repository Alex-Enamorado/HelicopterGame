#ifndef SPRITES_H
#define SPRITES_H
#include <QPixmap>
#include <QString>
#include <QPushButton>
#include <QColor>
#include <QGraphicsPixmapItem>

// Grosor en pixeles del contorno rojo de los objetos con los que se puede chocar
const int grosorContorno = 3;

// Carga una imagen de los recursos y la agranda sin suavizar (pixel art)
QPixmap cargarSprite(const QString &ruta, double escala = 2);

// Devuelve la misma imagen toda de un color (negro para la skin secreta, rojo para los contornos)
QPixmap crearSilueta(const QPixmap &imagen, const QColor &color = QColor(0, 0, 0));

// Devuelve el contorno rojo de una imagen: grosorContorno pixeles mas grande por cada lado
QPixmap crearContorno(const QPixmap &imagen);

// Crea detras del objeto un sprite hijo para su contorno (se mueve, gira y se borra con el objeto)
QGraphicsPixmapItem *crearItemContorno(QGraphicsPixmapItem *objeto);

// Crea un boton que solo muestra una imagen del pack
QPushButton *crearBotonConImagen(const QString &rutaImagen, QWidget *widgetPadre, double escala = 2);

#endif
