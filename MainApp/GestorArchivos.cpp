#include "GestorArchivos.h"
#include "Constantes.h"
#include <QStandardPaths>
#include <QDir>
#include <fstream>
#include <sstream>
#include <cstdio>

using namespace std;

namespace{
    // Convierte un texto a entero; devuelve false si no es un numero valido (por ejemplo "12a")
    bool convertirEntero(const string &texto, int &valor){
        stringstream lector(texto);
        lector >> valor;
        return !lector.fail() && lector.eof();
    }

    bool convertirDecimal(const string &texto, double &valor){
        stringstream lector(texto);
        lector >> valor;
        return !lector.fail() && lector.eof();
    }
}

// Los archivos van en la carpeta de datos del usuario, que siempre se puede escribir
// (la carpeta del .exe puede ser de solo lectura si el juego esta en Archivos de programa)
GestorArchivos::GestorArchivos(){
    carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(carpeta);
}

string GestorArchivos::rutaDe(const QString &nombreArchivo) const{
    QString ruta = carpeta + "/" + nombreArchivo;
    return string(ruta.toLocal8Bit().constData());
}

// Lee records.txt: un record por renglon con el formato nombre;puntaje;nivel
int GestorArchivos::leerRecords(Record lista[], int maximo) const{
    ifstream archivo(rutaDe("records.txt"));
    if(!archivo.is_open()){
        return 0;   // la primera vez el archivo todavia no existe
    }

    int cantidad = 0;
    string linea;
    while(cantidad < maximo && getline(archivo, linea)){
        stringstream partes(linea);
        string nombre;
        string textoPuntaje;
        string textoNivel;
        getline(partes, nombre, ';');
        getline(partes, textoPuntaje, ';');
        getline(partes, textoNivel, ';');

        int puntaje = 0;
        int nivel = 0;
        // Un renglon danado (sin los ; o con letras en los numeros) se ignora
        if(nombre.empty() || !convertirEntero(textoPuntaje, puntaje) || !convertirEntero(textoNivel, nivel)){
            continue;
        }
        lista[cantidad].nombre = QString::fromStdString(nombre);
        lista[cantidad].puntaje = puntaje;
        lista[cantidad].nivel = nivel;
        cantidad++;
    }
    archivo.close();
    return cantidad;
}

// Agrega un record, ordena y vuelve a escribir solo los 10 mejores.
// Devuelve el puesto que obtuvo (1 a 10) o 0 si no entro en la tabla.
int GestorArchivos::guardarRecord(const QString &nombre, int puntaje, int nivel){
    Record lista[maximoRecords + 1];
    int cantidad = leerRecords(lista, maximoRecords);

    // El puesto es uno mas que los records que ya tienen un puntaje mayor o igual
    int puesto = 1;
    for(int i = 0; i < cantidad; i++){
        if(lista[i].puntaje >= puntaje){
            puesto++;
        }
    }

    lista[cantidad].nombre = limpiarNombre(nombre);
    lista[cantidad].puntaje = puntaje;
    lista[cantidad].nivel = nivel;
    cantidad++;
    ordenarRecords(lista, cantidad);
    if(cantidad > maximoRecords){
        cantidad = maximoRecords;   // el ultimo queda fuera de la tabla
    }

    ofstream archivo(rutaDe("records.txt"), ios::out | ios::trunc);
    if(!archivo.is_open()){
        return 0;
    }
    for(int i = 0; i < cantidad; i++){
        archivo << lista[i].nombre.toStdString() << ';' << lista[i].puntaje << ';' << lista[i].nivel << '\n';
    }
    archivo.close();

    if(puesto > maximoRecords){
        return 0;
    }
    return puesto;
}

// Ordenamiento por insercion, de mayor a menor puntaje
void GestorArchivos::ordenarRecords(Record lista[], int cantidad){
    for(int i = 1; i < cantidad; i++){
        Record actual = lista[i];
        int j = i - 1;
        // Se corren a la derecha los que tienen menos puntos que el actual
        while(j >= 0 && lista[j].puntaje < actual.puntaje){
            lista[j + 1] = lista[j];
            j--;
        }
        lista[j + 1] = actual;
    }
}

// Busqueda lineal sin distinguir mayusculas. Como la lista esta ordenada,
// el primero que coincide es el mejor record de ese jugador. Devuelve -1 si no esta.
int GestorArchivos::buscarRecord(const Record lista[], int cantidad, const QString &nombre){
    for(int i = 0; i < cantidad; i++){
        if(lista[i].nombre.compare(nombre.trimmed(), Qt::CaseInsensitive) == 0){
            return i;
        }
    }
    return -1;
}

// tiempos.txt guarda un renglon por nivel: nivel;nombre;segundos
bool GestorArchivos::leerMejorTiempo(int nivel, QString &nombre, double &segundos) const{
    ifstream archivo(rutaDe("tiempos.txt"));
    if(!archivo.is_open()){
        return false;
    }
    string linea;
    while(getline(archivo, linea)){
        stringstream partes(linea);
        string textoNivel;
        string textoNombre;
        string textoSegundos;
        getline(partes, textoNivel, ';');
        getline(partes, textoNombre, ';');
        getline(partes, textoSegundos, ';');

        int nivelLeido = 0;
        double segundosLeidos = 0;
        if(convertirEntero(textoNivel, nivelLeido) && convertirDecimal(textoSegundos, segundosLeidos)
           && nivelLeido == nivel){
            nombre = QString::fromStdString(textoNombre);
            segundos = segundosLeidos;
            return true;
        }
    }
    return false;
}

// Guarda el tiempo si es el mejor de ese nivel. Devuelve true si fue un nuevo mejor tiempo.
bool GestorArchivos::registrarTiempo(int nivel, const QString &nombre, double segundos){
    if(nivel < 1 || nivel > cantidadNiveles){
        return false;
    }

    // Se leen los tres niveles en arreglos fijos (la casilla 0 no se usa)
    QString nombres[cantidadNiveles + 1];
    double tiempos[cantidadNiveles + 1] = {0};
    bool hayTiempo[cantidadNiveles + 1];
    for(int i = 1; i <= cantidadNiveles; i++){
        hayTiempo[i] = leerMejorTiempo(i, nombres[i], tiempos[i]);
    }

    if(hayTiempo[nivel] && tiempos[nivel] <= segundos){
        return false;
    }
    nombres[nivel] = limpiarNombre(nombre);
    tiempos[nivel] = segundos;
    hayTiempo[nivel] = true;

    ofstream archivo(rutaDe("tiempos.txt"), ios::out | ios::trunc);
    if(!archivo.is_open()){
        return false;
    }
    for(int i = 1; i <= cantidadNiveles; i++){
        if(hayTiempo[i]){
            archivo << i << ';' << nombres[i].toStdString() << ';' << tiempos[i] << '\n';
        }
    }
    archivo.close();
    return true;
}

// partida.txt tiene un solo renglon: nombre;nivel;puntaje (el nivel que sigue)
void GestorArchivos::guardarPartida(const QString &nombre, int nivel, int puntaje){
    ofstream archivo(rutaDe("partida.txt"), ios::out | ios::trunc);
    if(!archivo.is_open()){
        return;
    }
    archivo << limpiarNombre(nombre).toStdString() << ';' << nivel << ';' << puntaje << '\n';
    archivo.close();
}

bool GestorArchivos::cargarPartida(QString &nombre, int &nivel, int &puntaje) const{
    ifstream archivo(rutaDe("partida.txt"));
    if(!archivo.is_open()){
        return false;
    }
    string linea;
    if(!getline(archivo, linea)){
        return false;
    }
    stringstream partes(linea);
    string textoNombre;
    string textoNivel;
    string textoPuntaje;
    getline(partes, textoNombre, ';');
    getline(partes, textoNivel, ';');
    getline(partes, textoPuntaje, ';');

    int nivelLeido = 0;
    int puntajeLeido = 0;
    // Si el archivo fue modificado a mano y no tiene sentido, no se carga
    if(textoNombre.empty() || !convertirEntero(textoNivel, nivelLeido) || !convertirEntero(textoPuntaje, puntajeLeido)){
        return false;
    }
    if(nivelLeido < 1 || nivelLeido > cantidadNiveles || puntajeLeido < 0){
        return false;
    }
    nombre = QString::fromStdString(textoNombre);
    nivel = nivelLeido;
    puntaje = puntajeLeido;
    return true;
}

void GestorArchivos::borrarPartida(){
    remove(rutaDe("partida.txt").c_str());
}

// progreso.txt guarda el nivel mas alto que se puede elegir en la seleccion de niveles
int GestorArchivos::leerNivelDesbloqueado() const{
    ifstream archivo(rutaDe("progreso.txt"));
    int nivel = 1;
    if(archivo.is_open()){
        string linea;
        if(getline(archivo, linea) && convertirEntero(linea, nivel)){
            if(nivel < 1){
                nivel = 1;
            }
            if(nivel > cantidadNiveles){
                nivel = cantidadNiveles;
            }
            return nivel;
        }
    }
    return 1;
}

void GestorArchivos::desbloquearNivel(int nivel){
    if(nivel <= leerNivelDesbloqueado() || nivel > cantidadNiveles){
        return;
    }
    ofstream archivo(rutaDe("progreso.txt"), ios::out | ios::trunc);
    if(archivo.is_open()){
        archivo << nivel << '\n';
        archivo.close();
    }
}

QString GestorArchivos::leerUltimoJugador() const{
    ifstream archivo(rutaDe("jugador.txt"));
    string linea;
    if(archivo.is_open() && getline(archivo, linea)){
        return limpiarNombre(QString::fromStdString(linea));
    }
    return "PILOTO";
}

void GestorArchivos::guardarUltimoJugador(const QString &nombre){
    ofstream archivo(rutaDe("jugador.txt"), ios::out | ios::trunc);
    if(archivo.is_open()){
        archivo << limpiarNombre(nombre).toStdString() << '\n';
        archivo.close();
    }
}

// skins.txt tiene tres renglones: las monedas, la skin que se usa
// y un 1 o un 0 por cada skin, segun si ya se gano (por ejemplo 1001000)
Garaje GestorArchivos::leerGaraje() const{
    Garaje garaje;
    ifstream archivo(rutaDe("skins.txt"));
    if(!archivo.is_open()){
        return garaje;   // la primera vez no hay monedas ni skins ganadas
    }
    string textoMonedas;
    string textoSkin;
    string textoSkins;
    getline(archivo, textoMonedas);
    getline(archivo, textoSkin);
    getline(archivo, textoSkins);
    archivo.close();

    int monedas = 0;
    if(convertirEntero(textoMonedas, monedas) && monedas >= 0){
        garaje.monedas = monedas;
    }
    // La skin 0 no se lee: siempre se tiene
    for(int i = 1; i < cantidadSkins && i < (int)textoSkins.size(); i++){
        garaje.tieneSkin[i] = textoSkins[i] == '1';
    }
    // Solo se usa la skin guardada si existe y ya se gano; si no, la original
    int skin = 0;
    if(convertirEntero(textoSkin, skin) && skin >= 0 && skin < cantidadSkins && garaje.tieneSkin[skin]){
        garaje.skinActual = skin;
    }
    return garaje;
}

void GestorArchivos::guardarGaraje(const Garaje &garaje){
    ofstream archivo(rutaDe("skins.txt"), ios::out | ios::trunc);
    if(!archivo.is_open()){
        return;
    }
    archivo << garaje.monedas << '\n' << garaje.skinActual << '\n';
    for(int i = 0; i < cantidadSkins; i++){
        if(garaje.tieneSkin[i]){
            archivo << '1';
        } else {
            archivo << '0';
        }
    }
    archivo << '\n';
    archivo.close();
}

// Sin espacios en los extremos, sin ; (es el separador de los archivos) y de 12 letras como maximo
QString GestorArchivos::limpiarNombre(const QString &nombre){
    QString limpio = nombre;
    limpio.remove(';');
    limpio = limpio.trimmed().left(12);
    if(limpio.isEmpty()){
        return "PILOTO";
    }
    return limpio;
}
