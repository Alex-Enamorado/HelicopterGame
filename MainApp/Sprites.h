#ifndef SPRITES_H
#define SPRITES_H
#include <QPixmap>
#include <QString>

// Carga una imagen de los recursos y la agranda sin suavizar (pixel art)
QPixmap cargarSprite(const QString &ruta, int escala = 2);

#endif
