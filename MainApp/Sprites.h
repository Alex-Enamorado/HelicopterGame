#ifndef SPRITES_H
#define SPRITES_H
#include <QPixmap>
#include <QString>
#include <QPushButton>

// Carga una imagen de los recursos y la agranda sin suavizar (pixel art)
QPixmap cargarSprite(const QString &ruta, double escala = 2);

// Devuelve la misma imagen toda en negro (la silueta de la skin secreta)
QPixmap crearSilueta(const QPixmap &imagen);

// Crea un boton que solo muestra una imagen del pack
QPushButton *crearBotonConImagen(const QString &rutaImagen, QWidget *widgetPadre, double escala = 2);

#endif
