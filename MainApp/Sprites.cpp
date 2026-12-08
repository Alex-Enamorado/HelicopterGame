#include "Sprites.h"
#include <QIcon>
#include <QImage>
#include <QColor>
#include <QPainter>

using namespace std;

QPixmap cargarSprite(const QString &ruta, double escala){
    QPixmap imagen(ruta);
    // FastTransformation copia cada pixel sin mezclarlo, asi no se ve borroso
    int ancho = (int)(imagen.width() * escala);
    int alto = (int)(imagen.height() * escala);
    return imagen.scaled(ancho, alto, Qt::IgnoreAspectRatio, Qt::FastTransformation);
}

// Devuelve una copia de la imagen con todos sus pixeles visibles del color pedido
QPixmap crearSilueta(const QPixmap &imagen, const QColor &color){
    // QImage deja leer y cambiar pixel por pixel
    QImage pixeles = imagen.toImage();
    for(int y = 0; y < pixeles.height(); y++){
        for(int x = 0; x < pixeles.width(); x++){
            QColor colorPixel = pixeles.pixelColor(x, y);
            // Los pixeles transparentes (alpha 0) se quedan igual; los que se ven pasan al color pedido
            if(colorPixel.alpha() > 0){
                pixeles.setPixelColor(x, y, QColor(color.red(), color.green(), color.blue(), colorPixel.alpha()));
            }
        }
    }
    return QPixmap::fromImage(pixeles);
}

// La silueta roja se dibuja en cada posicion de un cuadrado alrededor del centro (corrida hasta
// grosorContorno pixeles para cada lado). Encima va el sprite, asi que solo se ve el borde rojo
QPixmap crearContorno(const QPixmap &imagen){
    QPixmap silueta = crearSilueta(imagen, QColor(255, 40, 40));
    int ancho = imagen.width() + 2 * grosorContorno;
    int alto = imagen.height() + 2 * grosorContorno;
    QPixmap contorno(ancho, alto);
    contorno.fill(Qt::transparent);
    QPainter pintor(&contorno);
    for(int x = 0; x <= 2 * grosorContorno; x++){
        for(int y = 0; y <= 2 * grosorContorno; y++){
            pintor.drawPixmap(x, y, silueta);
        }
    }
    pintor.end();
    return contorno;
}

QGraphicsPixmapItem *crearItemContorno(QGraphicsPixmapItem *objeto){
    // Al darle un padre, el contorno se mueve, gira y se borra junto con el objeto.
    // No cuenta en los choques: collidesWithItem solo mira la forma del objeto
    QGraphicsPixmapItem *contorno = new QGraphicsPixmapItem(objeto);
    contorno->setFlag(QGraphicsItem::ItemStacksBehindParent);
    contorno->setPos(-grosorContorno, -grosorContorno);
    return contorno;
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
