#include "Animacion.h"
#include "Sprites.h"
#include <QTransform>

using namespace std;

void Animacion::cargar(const QString &rutaBase, int cantidad, double segundosEntreFrames, bool seRepite, bool reflejar, double escala){
    if(cantidad > maximoFrames){
        cantidad = maximoFrames;
    }

    // carga frames
    for(int i = 0; i < cantidad; i++){
        QString ruta = rutaBase + "_0" + QString::number(i) + ".png";
        frames[i] = cargarSprite(ruta, escala);
        // voltear imagen
        if(reflejar){
            QTransform espejo;
            espejo.scale(-1, 1);
            frames[i] = frames[i].transformed(espejo);
        }
    }

    cantidadFrames = cantidad;
    segundosPorFrame = segundosEntreFrames;
    repetir = seRepite;
    reiniciar();
}

void Animacion::actualizar(double segundosTranscurridos){
    tiempoAcumulado += segundosTranscurridos;
    if(tiempoAcumulado < segundosPorFrame){
        return;
    }

    tiempoAcumulado = 0;
    indiceActual++;
    if(indiceActual >= cantidadFrames){
        if(repetir){
            indiceActual = 0;
        } else {
            indiceActual = cantidadFrames - 1;
            terminada = true;
        }
    }
}

void Animacion::reiniciar(){
    indiceActual = 0;
    tiempoAcumulado = 0;
    terminada = false;
}

QPixmap Animacion::frameActual() const{
    return frames[indiceActual];
}

// contorno rojo
void Animacion::prepararContornos(){
    for(int i = 0; i < cantidadFrames; i++){
        contornos[i] = crearContorno(frames[i]);
    }
}

QPixmap Animacion::contornoActual() const{
    return contornos[indiceActual];
}

// si ya termino
bool Animacion::termino() const{
    return terminada;
}
