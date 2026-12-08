#include "Ruleta.h"
#include "Sprites.h"
#include <QPainter>
#include <QRandomGenerator>

using namespace std;

const double desaceleracion = 260;       // grados por segundo que pierde en cada segundo
const double segundosPorCuadro = 0.016;  // el temporizador avanza cada 16 ms
const double velocidadSecreta = 60;      // en el sector secreto la rueda no va mas lento que esto
const double radio = 180;
// Cada sector tiene un color parecido al de su skin; el ultimo (gris) es el de la skin secreta
const QColor coloresSectores[] = { QColor(200, 160, 96), QColor(220, 230, 240), QColor(42, 90, 168),
                                   QColor(200, 60, 60), QColor(48, 52, 56), QColor(90, 58, 154),
                                   QColor(120, 120, 130) };

Ruleta::Ruleta(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    setFixedSize(400, 400);
    // En cada sector va el primer frame de la skin; la skin 0 no esta en la rueda
    for(int i = 0; i < sectorSecreto; i++){
        imagenesSectores[i] = cargarSprite(carpetasSkins[i + 1] + "/idle_00.png", 1.5);
    }
    // La skin secreta es una cualquiera pintada toda de negro: solo se ve su silueta
    imagenesSectores[sectorSecreto] = crearSilueta(cargarSprite(":/helicoptero/idle_00.png", 1.5));
    connect(&temporizador, &QTimer::timeout, this, &Ruleta::avanzarGiro);
}

// Empieza con una velocidad al azar; por eso el sector donde se detiene tambien es al azar
void Ruleta::girar(){
    if(estaGirando()){
        return;
    }
    velocidad = 600 + QRandomGenerator::global()->bounded(500);   // de 600 a 1099 grados por segundo
    temporizador.start(16);
}

bool Ruleta::estaGirando() const{
    return temporizador.isActive();
}

// Movimiento con desaceleracion constante, igual que la fisica del helicoptero:
// angulo += velocidad * tiempo   y   velocidad -= desaceleracion * tiempo
void Ruleta::avanzarGiro(){
    angulo += velocidad * segundosPorCuadro;
    if(angulo >= 360){
        angulo -= 360;
    }
    // La skin secreta no se puede ganar: en su sector la rueda no frena por debajo de
    // velocidadSecreta, asi siempre termina de pasarlo y se detiene en el sector que sigue
    if(sectorEnFlecha() == sectorSecreto && velocidad < velocidadSecreta){
        velocidad = velocidadSecreta;
    } else {
        velocidad -= desaceleracion * segundosPorCuadro;
    }
    if(velocidad <= 0){
        velocidad = 0;
        temporizador.stop();
        // El sector 0 de la rueda es la skin 1 (el sector secreto nunca llega aqui)
        emit premioObtenido(sectorEnFlecha() + 1);
    }
    update();   // pide que se vuelva a llamar a paintEvent
}

// La flecha esta arriba. Si la rueda giro "angulo" grados a la derecha,
// debajo de la flecha quedo el punto de la rueda que estaba en 360 - angulo
int Ruleta::sectorEnFlecha() const{
    double puntoBajoFlecha = 360 - angulo;
    if(puntoBajoFlecha >= 360){
        puntoBajoFlecha -= 360;
    }
    double anguloSector = 360.0 / cantidadSectores;
    int sector = (int)(puntoBajoFlecha / anguloSector);
    if(sector >= cantidadSectores){
        sector = cantidadSectores - 1;
    }
    return sector;
}

// Qt llama a paintEvent cada vez que hay que volver a dibujar la rueda (por ejemplo despues de update())
void Ruleta::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.setRenderHint(QPainter::Antialiasing);
    QPointF centro(width() / 2.0, height() / 2.0 + 12);

    // Borde dorado de la rueda
    pintor.setPen(QPen(QColor(240, 192, 48), 8));
    pintor.setBrush(QColor(16, 24, 56));
    pintor.drawEllipse(centro, radio + 4, radio + 4);

    dibujarSectores(pintor, centro);

    // Centro de la rueda
    pintor.setPen(QPen(QColor(240, 192, 48), 4));
    pintor.setBrush(QColor(16, 24, 56));
    pintor.drawEllipse(centro, 22, 22);

    dibujarFlecha(pintor, centro);
}

// Los sectores se dibujan con el sistema de coordenadas girado: primero lo que giro la rueda
// (angulo) y despues un sector mas por cada sector anterior
void Ruleta::dibujarSectores(QPainter &pintor, QPointF centro){
    double anguloSector = 360.0 / cantidadSectores;
    pintor.save();
    pintor.translate(centro);
    pintor.rotate(angulo);
    QRectF circulo(-radio, -radio, radio * 2, radio * 2);

    // drawPie mide en dieciseisavos de grado: 90 * 16 es arriba y un tamano negativo avanza como el reloj.
    // Se suma 0.5 para redondear, asi los sectores cierran la vuelta completa
    int inicio = 90 * 16;
    int tamano = (int)(anguloSector * 16 + 0.5);

    for(int i = 0; i < cantidadSectores; i++){
        pintor.save();
        pintor.rotate(i * anguloSector);
        pintor.setPen(QPen(QColor(240, 192, 48), 3));
        pintor.setBrush(coloresSectores[i]);
        pintor.drawPie(circulo, inicio, -tamano);

        // La imagen de la skin va en la mitad del sector, a 66% del radio
        pintor.rotate(anguloSector / 2);
        QPixmap imagen = imagenesSectores[i];
        double imagenX = -imagen.width() / 2.0;
        double imagenY = -radio * 0.66 - imagen.height() / 2.0;
        pintor.drawPixmap(QPointF(imagenX, imagenY), imagen);
        pintor.restore();
    }
    pintor.restore();
}

// Flecha fija arriba (un triangulo con la punta hacia abajo): marca el sector que gana
void Ruleta::dibujarFlecha(QPainter &pintor, QPointF centro){
    QPointF puntas[3];
    puntas[0] = QPointF(centro.x() - 18, 4);
    puntas[1] = QPointF(centro.x() + 18, 4);
    puntas[2] = QPointF(centro.x(), 52);
    pintor.setPen(QPen(QColor(20, 16, 24), 3));
    pintor.setBrush(QColor(230, 60, 50));
    pintor.drawPolygon(puntas, 3);
}
