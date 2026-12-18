#ifndef SPRITES_H
#define SPRITES_H
#include <QPixmap>
#include <QString>
#include <QPushButton>
#include <QColor>
#include <QGraphicsPixmapItem>
#include <QPainter>

// grosor
const int grosorContorno = 3;

// cargar imagen
QPixmap cargarSprite(const QString &ruta, double escala = 2);

// silueta
QPixmap crearSilueta(const QPixmap &imagen, const QColor &color);

// contorno rojo
QPixmap crearContorno(const QPixmap &imagen);

// item contorno
QGraphicsPixmapItem *crearItemContorno(QGraphicsPixmapItem *objeto);

// boton imagen
QPushButton *crearBotonConImagen(const QString &rutaImagen, QWidget *widgetPadre, double escala);

// fondo de menus
void pintarFondo(QPainter &pintor, const QPixmap &imagen, int altoPantalla);

#endif
