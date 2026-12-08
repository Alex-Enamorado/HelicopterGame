#include "Sprites.h"
#include <QIcon>
#include <QImage>
#include <QColor>

using namespace std;

QPixmap cargarSprite(const QString &ruta, double escala){
    QPixmap imagen(ruta);
    // FastTransformation copia cada pixel sin mezclarlo, asi no se ve borroso
    int ancho = (int)(imagen.width() * escala);
    int alto = (int)(imagen.height() * escala);
    return imagen.scaled(ancho, alto, Qt::IgnoreAspectRatio, Qt::FastTransformation);
}

// Devuelve una copia de la imagen con todos sus pixeles visibles en negro
QPixmap crearSilueta(const QPixmap &imagen){
    // QImage deja leer y cambiar pixel por pixel
    QImage pixeles = imagen.toImage();
    for(int y = 0; y < pixeles.height(); y++){
        for(int x = 0; x < pixeles.width(); x++){
            QColor color = pixeles.pixelColor(x, y);
            // Los pixeles transparentes (alpha 0) se quedan igual; los que se ven pasan a negro
            if(color.alpha() > 0){
                pixeles.setPixelColor(x, y, QColor(0, 0, 0, color.alpha()));
            }
        }
    }
    return QPixmap::fromImage(pixeles);
}

QPushButton *crearBotonConImagen(const QString &rutaImagen, QWidget *widgetPadre, double escala){
    QPixmap imagenBoton = cargarSprite(rutaImagen, escala);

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
