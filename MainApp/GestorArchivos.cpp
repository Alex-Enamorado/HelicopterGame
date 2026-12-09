#include "GestorArchivos.h"
#include "Constantes.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QCryptographicHash>
#include <fstream>

using namespace std;

// Los archivos van en la carpeta de datos del usuario, que siempre se puede escribir
// (la carpeta del .exe puede ser de solo lectura si el juego esta en Archivos de programa).
// Hasta que alguien inicia sesion, los archivos de la cuenta se buscan en esa misma carpeta
GestorArchivos::GestorArchivos(){
    carpeta = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(carpeta);
    carpetaCuenta = carpeta;
}

// Desde aqui la partida, el progreso y las monedas se leen y guardan en la carpeta de esa cuenta
void GestorArchivos::setUsuario(const QString &usuario){
    carpetaCuenta = carpeta + "/cuentas/" + usuario;
    QDir().mkpath(carpetaCuenta);
}

// Ruta completa de un archivo de datos, como texto de C++ para ifstream y ofstream.
// toLocal8Bit la deja en el formato de Windows (sirve aunque la carpeta tenga tildes)
string GestorArchivos::rutaDe(const QString &nombreArchivo) const{
    QString ruta = carpeta + "/" + nombreArchivo;
    QByteArray rutaEnBytes = ruta.toLocal8Bit();
    string rutaFinal = rutaEnBytes.constData();
    return rutaFinal;
}

// Igual que rutaDe, pero dentro de la carpeta de la cuenta que inicio sesion
string GestorArchivos::rutaDeCuenta(const QString &nombreArchivo) const{
    QString ruta = carpetaCuenta + "/" + nombreArchivo;
    QByteArray rutaEnBytes = ruta.toLocal8Bit();
    string rutaFinal = rutaEnBytes.constData();
    return rutaFinal;
}

// La clave no se guarda: se guarda su huella SHA-256 (64 letras y numeros). Con la misma clave
// sale siempre la misma huella, pero con la huella no se puede saber la clave.
// Se le junta el usuario para que dos cuentas con la misma clave tengan huellas distintas
QString GestorArchivos::calcularHuella(const QString &usuario, const QString &clave) const{
    QString texto = usuario.toUpper() + ":" + clave;
    QByteArray huella = QCryptographicHash::hash(texto.toUtf8(), QCryptographicHash::Sha256);
    return QString(huella.toHex());
}

// cuentas.txt tiene un renglon por cuenta: usuario;huella.
// Busca sin distinguir mayusculas y devuelve el usuario como se guardo, o "" si no existe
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

// Agrega la cuenta al final de cuentas.txt. Devuelve false si ya existia o no se pudo escribir
bool GestorArchivos::crearCuenta(const QString &usuario, const QString &clave){
    if(buscarCuenta(usuario) != ""){
        return false;
    }
    // ios::app escribe al final sin borrar las cuentas que ya estaban
    ofstream archivo(rutaDe("cuentas.txt"), ios::app);
    if(!archivo.is_open()){
        return false;
    }
    archivo << usuario.toStdString() << ';' << calcularHuella(usuario, clave).toStdString() << '\n';
    archivo.close();
    return true;
}

// Calcula la huella de la clave escrita y la compara con la guardada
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

// Lee records.txt: un record por renglon con el formato nombre;puntaje;nivel
int GestorArchivos::leerRecords(Record lista[], int maximo) const{
    ifstream archivo(rutaDe("records.txt"));
    if(!archivo.is_open()){
        return 0;   // la primera vez el archivo todavia no existe
    }

    int cantidad = 0;
    string linea;
    while(cantidad < maximo && getline(archivo, linea)){
        // section(';', n, n) devuelve la parte n del renglon (empieza en 0)
        QString renglon = QString::fromStdString(linea);
        QString nombre = renglon.section(';', 0, 0);
        QString textoPuntaje = renglon.section(';', 1, 1);
        QString textoNivel = renglon.section(';', 2, 2);

        // toInt dice en esValido si el texto era un numero (por ejemplo "12a" no lo es)
        bool puntajeValido = false;
        bool nivelValido = false;
        int puntaje = textoPuntaje.toInt(&puntajeValido);
        int nivel = textoNivel.toInt(&nivelValido);

        // Un renglon danado (sin los ; o con letras en los numeros) se ignora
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

    // ofstream borra lo que tenia el archivo y lo escribe de nuevo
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

// Busqueda lineal sin distinguir mayusculas (se comparan los dos en mayusculas).
// Como la lista esta ordenada, el primero que coincide es el mejor record de ese jugador.
// Devuelve -1 si no esta.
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

// tiempos.txt guarda un renglon por nivel: nivel;nombre;segundos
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

        // Se salta el renglon si esta danado o si es de otro nivel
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

// Guarda el tiempo si es el mejor de ese nivel. Devuelve true si fue un nuevo mejor tiempo.
bool GestorArchivos::registrarTiempo(int nivel, const QString &nombre, double segundos){
    if(nivel < 1){
        return false;
    }
    if(nivel > cantidadNiveles){
        return false;
    }

    // Se leen los tres niveles en arreglos fijos (la casilla 0 no se usa)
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

    // Si ya habia un tiempo igual o mejor, no se cambia nada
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

// arcade.txt tiene un solo renglon con la mejor partida del arcade: nombre;puntaje;segundos;etapa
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

    // Si el archivo fue modificado a mano y no tiene sentido, no se usa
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

// Guarda la partida del arcade si tiene mas puntos que la mejor. Devuelve true si fue un nuevo record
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

// partida.txt tiene un solo renglon: nombre;nivel;puntaje (el nivel que sigue)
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

    // Si el archivo fue modificado a mano y no tiene sentido, no se carga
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

// progreso.txt guarda el nivel mas alto que se puede elegir en la seleccion de niveles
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
    // Solo se escribe si es un nivel nuevo y existe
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

// skins.txt tiene cuatro renglones: las monedas, la skin que se usa, un 1 o un 0 por cada skin
// segun si ya se gano (por ejemplo 1001000) y un 1 o un 0 por el arma y el escudo (por ejemplo 10).
// Los archivos de antes no tienen el cuarto renglon: se leen sin mejoras
Garaje GestorArchivos::leerGaraje() const{
    // Valores de la primera vez: sin monedas, solo con la skin original y sin mejoras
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

    // La skin 0 no se lee: siempre se tiene
    QString textoSkins = QString::fromStdString(lineaSkins);
    for(int i = 1; i < cantidadSkins; i++){
        // Primero se revisa que el renglon tenga esa letra (puede venir corto o vacio)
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

    // Solo se usa la skin guardada si existe y ya se gano; si no, la original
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

// Un renglon de volumen de opciones.txt: si no es un numero de 0 a 5 se usa el volumen inicial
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

// opciones.txt de la cuenta, cuatro renglones: musica (1 = SI, 0 = NO), volumen de la musica,
// efectos (1 o 0) y volumen de los efectos. Si el archivo no existe, todo sale encendido y en 3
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

// Sin espacios en los extremos, sin ; (es el separador de los archivos) y de 12 letras como maximo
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
