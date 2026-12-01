#ifndef SPRITES_H
#define SPRITES_H
#include <QPixmap>
#include <QString>
#include <QPushButton>

// Carga una imagen de los recursos y la agranda sin suavizar (pixel art)
QPixmap cargarSprite(const QString &ruta, int escala = 2);

// Crea un boton que solo muestra una imagen del pack
QPushButton *crearBotonConImagen(const QString &rutaImagen, QWidget *widgetPadre);

#endif
