#include "Sprites.h"

using namespace std;

QPixmap cargarSprite(const QString &ruta, int escala){
    QPixmap imagen(ruta);
    // FastTransformation copia cada pixel sin mezclarlo, asi no se ve borroso
    return imagen.scaled(imagen.width() * escala, imagen.height() * escala,
                         Qt::IgnoreAspectRatio, Qt::FastTransformation);
}
