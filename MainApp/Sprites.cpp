#include "Sprites.h"
#include <QIcon>
#include <QPainter>

using namespace std;

QPixmap cargarSprite(const QString &ruta, double escala){
    QPixmap imagen(ruta);
    // FastTransformation copia cada pixel sin mezclarlo, asi no se ve borroso
    int ancho = (int)(imagen.width() * escala);
    int alto = (int)(imagen.height() * escala);
    return imagen.scaled(ancho, alto, Qt::IgnoreAspectRatio, Qt::FastTransformation);
}

// Se dibuja la imagen y encima se pinta negro con SourceIn,
// que solo pinta donde ya habia pixeles (lo transparente queda transparente)
QPixmap crearSilueta(const QPixmap &imagen){
    QPixmap silueta(imagen.size());
    silueta.fill(Qt::transparent);
    QPainter pintor(&silueta);
    pintor.drawPixmap(0, 0, imagen);
    pintor.setCompositionMode(QPainter::CompositionMode_SourceIn);
    pintor.fillRect(silueta.rect(), Qt::black);
    pintor.end();
    return silueta;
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
