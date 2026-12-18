#include "Sprites.h"
#include <QIcon>
#include <QImage>
#include <QColor>
#include <QPainter>

using namespace std;

QPixmap cargarSprite(const QString &ruta, double escala){
    QPixmap imagen(ruta);
    // sin borroso
    int ancho = (int)(imagen.width() * escala);
    int alto = (int)(imagen.height() * escala);
    return imagen.scaled(ancho, alto, Qt::IgnoreAspectRatio, Qt::FastTransformation);
}

// silueta
QPixmap crearSilueta(const QPixmap &imagen, const QColor &color){
    // pixel por pixel
    QImage pixeles = imagen.toImage();
    for(int y = 0; y < pixeles.height(); y++){
        for(int x = 0; x < pixeles.width(); x++){
            QColor colorPixel = pixeles.pixelColor(x, y);
            // pintar visibles
            if(colorPixel.alpha() > 0){
                QColor nuevoColor(color.red(), color.green(), color.blue(), colorPixel.alpha());
                pixeles.setPixelColor(x, y, nuevoColor);
            }
        }
    }
    return QPixmap::fromImage(pixeles);
}

// contorno rojo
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
    // hijo del objeto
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

// fondo de menus
void pintarFondo(QPainter &pintor, const QPixmap &imagen, int altoPantalla){
    // crecer con la ventana (600 = alto original)
    double escala = altoPantalla / 600.0;
    int ancho = (int)(imagen.width() * escala);
    int alto = (int)(imagen.height() * escala);
    pintor.drawPixmap(QRect(0, altoPantalla - alto, ancho, alto), imagen);
}
