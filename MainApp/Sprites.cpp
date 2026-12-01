#include "Sprites.h"
#include <QIcon>

using namespace std;

QPixmap cargarSprite(const QString &ruta, int escala){
    QPixmap imagen(ruta);
    // FastTransformation copia cada pixel sin mezclarlo, asi no se ve borroso
    return imagen.scaled(imagen.width() * escala, imagen.height() * escala,
                         Qt::IgnoreAspectRatio, Qt::FastTransformation);
}

QPushButton *crearBotonConImagen(const QString &rutaImagen, QWidget *widgetPadre){
    QPixmap imagenBoton = cargarSprite(rutaImagen);

    QPushButton *nuevoBoton = new QPushButton(widgetPadre);
    nuevoBoton->setIcon(QIcon(imagenBoton));
    nuevoBoton->setIconSize(imagenBoton.size());
    nuevoBoton->setFixedSize(imagenBoton.size());
    nuevoBoton->setFlat(true);
    nuevoBoton->setFocusPolicy(Qt::NoFocus);
    nuevoBoton->setStyleSheet("QPushButton{border:none;background:transparent;}");
    nuevoBoton->setCursor(Qt::PointingHandCursor);
    return nuevoBoton;
}
