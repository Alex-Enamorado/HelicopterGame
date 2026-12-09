#include "GestorArchivos.h"
#include "Constantes.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QCryptographicHash>
#include <fstream>

using namespace std;

// carpeta datos
GestorArchivos::GestorArchivos(){
    carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(carpeta);
    carpetaCuenta = carpeta;
}

// carpeta cuenta
void GestorArchivos::setUsuario(const QString &usuario){
    carpetaCuenta = carpeta + "/cuentas/" + usuario;
    QDir().mkpath(carpetaCuenta);
}

// ruta archivo
string GestorArchivos::rutaDe(const QString &nombreArchivo) const{
    QString ruta = carpeta + "/" + nombreArchivo;
    QByteArray rutaEnBytes = ruta.toLocal8Bit();
    string rutaFinal = rutaEnBytes.constData();
    return rutaFinal;
}

// ruta cuenta
string GestorArchivos::rutaDeCuenta(const QString &nombreArchivo) const{
    QString ruta = carpetaCuenta + "/" + nombreArchivo;
    QByteArray rutaEnBytes = ruta.toLocal8Bit();
    string rutaFinal = rutaEnBytes.constData();
    return rutaFinal;
}

// hash clave
QString GestorArchivos::calcularHuella(const QString &usuario, const QString &clave) const{
    QString texto = usuario.toUpper() + ":" + clave;
    QByteArray huella = QCryptographicHash::hash(texto.toUtf8(), QCryptographicHash::Sha256);
    return QString(huella.toHex());
}

// buscar cuenta
QString GestorArchivos::buscarCuenta(const QString &usuario) const{
    ifstream archivo(rutaDe("cuentas.txt"));
    if(!archivo.is_open()){
        return "";
    }
    QString buscado = usuario.toUpper();
    string linea;
    while(getline(archivo, linea)){
        QString renglon = QString::fromStdString(linea);
        QString nombre = renglon.section(';', 0, 0);
        if(nombre.isEmpty()){
            continue;
        }
        if(nombre.toUpper() == buscado){
            return nombre;
        }
    }
    return "";
}

// nueva cuenta
bool GestorArchivos::crearCuenta(const QString &usuario, const QString &clave){
    if(buscarCuenta(usuario) != ""){
        return false;
    }
    // agregar al final
    ofstream archivo(rutaDe("cuentas.txt"), ios::app);
    if(!archivo.is_open()){
        return false;
    }
    archivo << usuario.toStdString() << ';' << calcularHuella(usuario, clave).toStdString() << '\n';
    archivo.close();
    return true;
}

// revisar clave
bool GestorArchivos::revisarClave(const QString &usuario, const QString &clave) const{
    ifstream archivo(rutaDe("cuentas.txt"));
    if(!archivo.is_open()){
        return false;
    }
    QString buscado = usuario.toUpper();
    string linea;
    while(getline(archivo, linea)){
        QString renglon = QString::fromStdString(linea);
        QString nombre = renglon.section(';', 0, 0);
        QString huellaGuardada = renglon.section(';', 1, 1);
        if(nombre.toUpper() != buscado){
            continue;
        }
        if(huellaGuardada == calcularHuella(nombre, clave)){
            return true;
        }
        return false;
    }
    return false;
}

// leer records
int GestorArchivos::leerRecords(Record lista[], int maximo) const{
    ifstream archivo(rutaDe("records.txt"));
    if(!archivo.is_open()){
        return 0;   // no existe
    }

    int cantidad = 0;
    string linea;
    while(getline(archivo, linea)){
        // ya esta lleno
        if(cantidad >= maximo){
            break;
        }
        // separar
        QString renglon = QString::fromStdString(linea);
        QString nombre = renglon.section(';', 0, 0);
        QString textoPuntaje = renglon.section(';', 1, 1);
        QString textoNivel = renglon.section(';', 2, 2);

        // validar numero
        bool puntajeValido = false;
        bool nivelValido = false;
        int puntaje = textoPuntaje.toInt(&puntajeValido);
        int nivel = textoNivel.toInt(&nivelValido);

        // linea mala
        if(nombre.isEmpty()){
            continue;
        }
        if(!puntajeValido){
            continue;
        }
        if(!nivelValido){
            continue;
        }
        lista[cantidad].nombre = nombre;
        lista[cantidad].puntaje = puntaje;
        lista[cantidad].nivel = nivel;
        cantidad++;
    }
    archivo.close();
    return cantidad;
}

// guardar record
int GestorArchivos::guardarRecord(const QString &nombre, int puntaje, int nivel){
    Record lista[maximoRecords + 1];
    int cantidad = leerRecords(lista, maximoRecords);

    // calcular puesto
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
        cantidad = maximoRecords;   // sacar ultimo
    }

    // reescribir
    ofstream archivo(rutaDe("records.txt"));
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

// insercion
void GestorArchivos::ordenarRecords(Record lista[], int cantidad){
    for(int i = 1; i < cantidad; i++){
        Record actual = lista[i];
        int j = i - 1;
        // correr
        while(j >= 0){
            // ya ordenado
            if(lista[j].puntaje >= actual.puntaje){
                break;
            }
            lista[j + 1] = lista[j];
            j--;
        }
        lista[j + 1] = actual;
    }
}

// busqueda lineal
int GestorArchivos::buscarRecord(const Record lista[], int cantidad, const QString &nombre){
    QString nombreBuscado = nombre.trimmed();
    nombreBuscado = nombreBuscado.toUpper();
    for(int i = 0; i < cantidad; i++){
        QString nombreDelRecord = lista[i].nombre.toUpper();
        if(nombreDelRecord == nombreBuscado){
            return i;
        }
    }
    return -1;
}

// mejor tiempo
bool GestorArchivos::leerMejorTiempo(int nivel, QString &nombre, double &segundos) const{
    ifstream archivo(rutaDe("tiempos.txt"));
    if(!archivo.is_open()){
        return false;
    }
    string linea;
    while(getline(archivo, linea)){
        QString renglon = QString::fromStdString(linea);
        QString textoNivel = renglon.section(';', 0, 0);
        QString textoNombre = renglon.section(';', 1, 1);
        QString textoSegundos = renglon.section(';', 2, 2);

        bool nivelValido = false;
        bool segundosValidos = false;
        int nivelLeido = textoNivel.toInt(&nivelValido);
        double segundosLeidos = textoSegundos.toDouble(&segundosValidos);

        // saltar linea
        if(!nivelValido){
            continue;
        }
        if(!segundosValidos){
            continue;
        }
        if(nivelLeido != nivel){
            continue;
        }
        nombre = textoNombre;
        segundos = segundosLeidos;
        return true;
    }
    return false;
}

// guardar tiempo
bool GestorArchivos::registrarTiempo(int nivel, const QString &nombre, double segundos){
    if(nivel < 1){
        return false;
    }
    if(nivel > cantidadNiveles){
        return false;
    }

    // arreglos
    QString nombres[cantidadNiveles + 1];
    double tiempos[cantidadNiveles + 1];
    bool hayTiempo[cantidadNiveles + 1];
    for(int i = 0; i <= cantidadNiveles; i++){
        tiempos[i] = 0;
        hayTiempo[i] = false;
    }
    for(int i = 1; i <= cantidadNiveles; i++){
        hayTiempo[i] = leerMejorTiempo(i, nombres[i], tiempos[i]);
    }

    // no es mejor
    if(hayTiempo[nivel] && tiempos[nivel] <= segundos){
        return false;
    }
    nombres[nivel] = limpiarNombre(nombre);
    tiempos[nivel] = segundos;
    hayTiempo[nivel] = true;

    ofstream archivo(rutaDe("tiempos.txt"));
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

// leer arcade
bool GestorArchivos::leerMejorArcade(ResultadoArcade &resultado) const{
    ifstream archivo(rutaDe("arcade.txt"));
    if(!archivo.is_open()){
        return false;
    }
    string linea;
    if(!getline(archivo, linea)){
        return false;
    }

    QString renglon = QString::fromStdString(linea);
    QString textoNombre = renglon.section(';', 0, 0);
    QString textoPuntaje = renglon.section(';', 1, 1);
    QString textoSegundos = renglon.section(';', 2, 2);
    QString textoEtapa = renglon.section(';', 3, 3);

    bool puntajeValido = false;
    bool segundosValidos = false;
    bool etapaValida = false;
    int puntajeLeido = textoPuntaje.toInt(&puntajeValido);
    double segundosLeidos = textoSegundos.toDouble(&segundosValidos);
    int etapaLeida = textoEtapa.toInt(&etapaValida);

    // validar
    if(textoNombre.isEmpty()){
        return false;
    }
    if(!puntajeValido){
        return false;
    }
    if(!segundosValidos){
        return false;
    }
    if(!etapaValida){
        return false;
    }
    if(puntajeLeido < 0){
        return false;
    }
    if(segundosLeidos < 0){
        return false;
    }
    if(etapaLeida < 1){
        return false;
    }
    resultado.nombre = textoNombre;
    resultado.puntaje = puntajeLeido;
    resultado.segundos = segundosLeidos;
    resultado.etapa = etapaLeida;
    return true;
}

// guardar arcade
bool GestorArchivos::guardarArcade(const QString &nombre, int puntaje, double segundos, int etapa){
    ResultadoArcade mejor;
    bool hayMejor = leerMejorArcade(mejor);
    if(hayMejor && mejor.puntaje >= puntaje){
        return false;
    }

    ofstream archivo(rutaDe("arcade.txt"));
    if(!archivo.is_open()){
        return false;
    }
    QString nombreLimpio = limpiarNombre(nombre);
    archivo << nombreLimpio.toStdString() << ';' << puntaje << ';' << segundos << ';' << etapa << '\n';
    archivo.close();
    return true;
}

// guardar partida
void GestorArchivos::guardarPartida(const QString &nombre, int nivel, int puntaje){
    ofstream archivo(rutaDeCuenta("partida.txt"));
    if(!archivo.is_open()){
        return;
    }
    QString nombreLimpio = limpiarNombre(nombre);
    archivo << nombreLimpio.toStdString() << ';' << nivel << ';' << puntaje << '\n';
    archivo.close();
}

bool GestorArchivos::cargarPartida(QString &nombre, int &nivel, int &puntaje) const{
    ifstream archivo(rutaDeCuenta("partida.txt"));
    if(!archivo.is_open()){
        return false;
    }
    string linea;
    if(!getline(archivo, linea)){
        return false;
    }

    QString renglon = QString::fromStdString(linea);
    QString textoNombre = renglon.section(';', 0, 0);
    QString textoNivel = renglon.section(';', 1, 1);
    QString textoPuntaje = renglon.section(';', 2, 2);

    bool nivelValido = false;
    bool puntajeValido = false;
    int nivelLeido = textoNivel.toInt(&nivelValido);
    int puntajeLeido = textoPuntaje.toInt(&puntajeValido);

    // validar
    if(textoNombre.isEmpty()){
        return false;
    }
    if(!nivelValido){
        return false;
    }
    if(!puntajeValido){
        return false;
    }
    if(nivelLeido < 1){
        return false;
    }
    if(nivelLeido > cantidadNiveles){
        return false;
    }
    if(puntajeLeido < 0){
        return false;
    }
    nombre = textoNombre;
    nivel = nivelLeido;
    puntaje = puntajeLeido;
    return true;
}

void GestorArchivos::borrarPartida(){
    QFile::remove(carpetaCuenta + "/partida.txt");
}

// nivel desbloqueado
int GestorArchivos::leerNivelDesbloqueado() const{
    ifstream archivo(rutaDeCuenta("progreso.txt"));
    if(!archivo.is_open()){
        return 1;
    }
    string linea;
    if(!getline(archivo, linea)){
        return 1;
    }

    QString textoNivel = QString::fromStdString(linea);
    bool nivelValido = false;
    int nivel = textoNivel.toInt(&nivelValido);
    if(!nivelValido){
        return 1;
    }
    if(nivel < 1){
        nivel = 1;
    }
    if(nivel > cantidadNiveles){
        nivel = cantidadNiveles;
    }
    return nivel;
}

void GestorArchivos::desbloquearNivel(int nivel){
    // nivel nuevo
    if(nivel <= leerNivelDesbloqueado()){
        return;
    }
    if(nivel > cantidadNiveles){
        return;
    }
    ofstream archivo(rutaDeCuenta("progreso.txt"));
    if(archivo.is_open()){
        archivo << nivel << '\n';
        archivo.close();
    }
}

QString GestorArchivos::leerUltimoJugador() const{
    ifstream archivo(rutaDe("jugador.txt"));
    if(!archivo.is_open()){
        return "PILOTO";
    }
    string linea;
    if(!getline(archivo, linea)){
        return "PILOTO";
    }
    QString nombre = QString::fromStdString(linea);
    return limpiarNombre(nombre);
}

void GestorArchivos::guardarUltimoJugador(const QString &nombre){
    ofstream archivo(rutaDe("jugador.txt"));
    if(archivo.is_open()){
        QString nombreLimpio = limpiarNombre(nombre);
        archivo << nombreLimpio.toStdString() << '\n';
        archivo.close();
    }
}

// leer skins
Garaje GestorArchivos::leerGaraje() const{
    // valores iniciales
    Garaje garaje;
    garaje.monedas = 0;
    garaje.skinActual = 0;
    for(int i = 0; i < cantidadSkins; i++){
        garaje.tieneSkin[i] = false;
    }
    garaje.tieneSkin[0] = true;
    for(int i = 0; i < cantidadMejoras; i++){
        garaje.tieneMejora[i] = false;
    }

    ifstream archivo(rutaDeCuenta("skins.txt"));
    if(!archivo.is_open()){
        return garaje;
    }
    string lineaMonedas;
    string lineaSkin;
    string lineaSkins;
    string lineaMejoras;
    getline(archivo, lineaMonedas);
    getline(archivo, lineaSkin);
    getline(archivo, lineaSkins);
    getline(archivo, lineaMejoras);
    archivo.close();

    QString textoMonedas = QString::fromStdString(lineaMonedas);
    bool monedasValidas = false;
    int monedas = textoMonedas.toInt(&monedasValidas);
    if(monedasValidas){
        if(monedas >= 0){
            garaje.monedas = monedas;
        }
    }

    // la 0 siempre
    QString textoSkins = QString::fromStdString(lineaSkins);
    for(int i = 1; i < cantidadSkins; i++){
        // revisar largo
        if(i < textoSkins.length()){
            if(textoSkins[i] == '1'){
                garaje.tieneSkin[i] = true;
            }
        }
    }

    QString textoMejoras = QString::fromStdString(lineaMejoras);
    for(int i = 0; i < cantidadMejoras; i++){
        if(i < textoMejoras.length()){
            if(textoMejoras[i] == '1'){
                garaje.tieneMejora[i] = true;
            }
        }
    }

    // skin actual
    QString textoSkin = QString::fromStdString(lineaSkin);
    bool skinValida = false;
    int skin = textoSkin.toInt(&skinValida);
    if(!skinValida){
        return garaje;
    }
    if(skin < 0){
        return garaje;
    }
    if(skin >= cantidadSkins){
        return garaje;
    }
    if(garaje.tieneSkin[skin]){
        garaje.skinActual = skin;
    }
    return garaje;
}

void GestorArchivos::guardarGaraje(const Garaje &garaje){
    ofstream archivo(rutaDeCuenta("skins.txt"));
    if(!archivo.is_open()){
        return;
    }
    archivo << garaje.monedas << '\n';
    archivo << garaje.skinActual << '\n';
    for(int i = 0; i < cantidadSkins; i++){
        if(garaje.tieneSkin[i]){
            archivo << '1';
        } else {
            archivo << '0';
        }
    }
    archivo << '\n';
    for(int i = 0; i < cantidadMejoras; i++){
        if(garaje.tieneMejora[i]){
            archivo << '1';
        } else {
            archivo << '0';
        }
    }
    archivo << '\n';
    archivo.close();
}

// leer volumen
int leerVolumen(const string &linea){
    QString texto = QString::fromStdString(linea);
    bool esNumero = false;
    int volumen = texto.toInt(&esNumero);
    if(!esNumero){
        return volumenInicial;
    }
    if(volumen < 0){
        return volumenInicial;
    }
    if(volumen > volumenMaximo){
        return volumenInicial;
    }
    return volumen;
}

// leer opciones
OpcionesAudio GestorArchivos::leerOpciones() const{
    OpcionesAudio opciones;
    ifstream archivo(rutaDeCuenta("opciones.txt"));
    if(!archivo.is_open()){
        return opciones;
    }
    string lineaMusica;
    string lineaVolumenMusica;
    string lineaEfectos;
    string lineaVolumenEfectos;
    getline(archivo, lineaMusica);
    getline(archivo, lineaVolumenMusica);
    getline(archivo, lineaEfectos);
    getline(archivo, lineaVolumenEfectos);
    archivo.close();

    if(lineaMusica == "0"){
        opciones.musica = false;
    }
    if(lineaEfectos == "0"){
        opciones.efectos = false;
    }
    opciones.volumenMusica = leerVolumen(lineaVolumenMusica);
    opciones.volumenEfectos = leerVolumen(lineaVolumenEfectos);
    return opciones;
}

void GestorArchivos::guardarOpciones(const OpcionesAudio &opciones){
    ofstream archivo(rutaDeCuenta("opciones.txt"));
    if(!archivo.is_open()){
        return;
    }
    if(opciones.musica){
        archivo << '1' << '\n';
    } else {
        archivo << '0' << '\n';
    }
    archivo << opciones.volumenMusica << '\n';
    if(opciones.efectos){
        archivo << '1' << '\n';
    } else {
        archivo << '0' << '\n';
    }
    archivo << opciones.volumenEfectos << '\n';
    archivo.close();
}

// limpiar nombre
QString GestorArchivos::limpiarNombre(const QString &nombre){
    QString limpio = nombre;
    limpio.remove(';');
    limpio = limpio.trimmed();
    limpio = limpio.left(12);
    if(limpio.isEmpty()){
        return "PILOTO";
    }
    return limpio;
}
