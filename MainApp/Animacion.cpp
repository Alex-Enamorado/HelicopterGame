#include "Animacion.h"
#include "Sprites.h"
#include <QTransform>

using namespace std;

void Animacion::cargar(const QString &rutaBase, int cantidad, double segundosEntreFrames, bool seRepite, bool reflejar, double escala){
    if(cantidad > maximoFrames){
        cantidad = maximoFrames;
    }

    // Los archivos se llaman, por ejemplo, idle_00.png, idle_01.png, ...
    for(int i = 0; i < cantidad; i++){
        QString ruta = rutaBase + "_0" + QString::number(i) + ".png";
        frames[i] = cargarSprite(ruta, escala);
        // Algunos sprites miran a la derecha y se necesitan mirando a la izquierda:
        // escalar x por -1 es como verlos en un espejo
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

// Calcula una sola vez el contorno rojo de cada frame (para los objetos con los que se puede chocar)
void Animacion::prepararContornos(){
    for(int i = 0; i < cantidadFrames; i++){
        contornos[i] = crearContorno(frames[i]);
    }
}

QPixmap Animacion::contornoActual() const{
    return contornos[indiceActual];
}

// Una animacion sin repeticion termina cuando ya mostro su ultimo frame completo
bool Animacion::termino() const{
    return terminada;
}
