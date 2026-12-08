#include "PantallaLogin.h"
#include "Sprites.h"
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPainter>

using namespace std;

// Estilo de las etiquetas USUARIO y CLAVE
const QString estiloEtiqueta =
    "color:#f0c030; background-color:#101838; border:3px solid #f0c030;"
    "font-family:Consolas; font-size:20px; font-weight:bold; padding:0px 8px;";
// Estilo de los dos campos de texto
const QString estiloCampo =
    "QLineEdit{background-color:#101838; border:3px solid #f0c030; color:#ffffff;"
    "font-family:Consolas; font-size:20px; padding-left:6px;}";
PantallaLogin::PantallaLogin(QWidget *widgetPadre)
    : QWidget(widgetPadre){
    imagenFondo = cargarSprite(":/fondos/map1_city.png");
    colorCielo = imagenFondo.toImage().pixelColor(0, 0);

    QLabel *logoDelJuego = new QLabel(this);
    logoDelJuego->setPixmap(cargarSprite(":/ui/logo_00.png", 1.5));

    // Las dos etiquetas tienen el mismo ancho para que los campos queden alineados
    QLabel *etiquetaUsuario = new QLabel("USUARIO:", this);
    etiquetaUsuario->setFixedSize(130, 38);
    etiquetaUsuario->setStyleSheet(estiloEtiqueta);
    QLabel *etiquetaClave = new QLabel("CLAVE:", this);
    etiquetaClave->setFixedSize(130, 38);
    etiquetaClave->setStyleSheet(estiloEtiqueta);

    campoUsuario = new QLineEdit(this);
    campoUsuario->setMaxLength(12);
    campoUsuario->setFixedSize(240, 38);
    campoUsuario->setPlaceholderText("3 a 12 letras");
    campoUsuario->setStyleSheet(estiloCampo);

    // EchoMode Password muestra puntos en lugar de las letras
    campoClave = new QLineEdit(this);
    campoClave->setMaxLength(20);
    campoClave->setFixedSize(240, 38);
    campoClave->setEchoMode(QLineEdit::Password);
    campoClave->setPlaceholderText("4 o mas");
    campoClave->setStyleSheet(estiloCampo);

    // Botones del pack: LOGIN entra con la cuenta y REGISTER crea una nueva
    QPushButton *botonEntrar = crearBotonConImagen(":/ui/btn_login_00.png", this, 1.5);
    QPushButton *botonCrear = crearBotonConImagen(":/ui/btn_register_00.png", this, 1.5);
    QPushButton *botonSalir = crearBotonConImagen(":/ui/btn_exit_00.png", this, 1.5);

    textoMensaje = new QLabel(this);
    textoMensaje->setFixedSize(380, 64);
    textoMensaje->setWordWrap(true);
    textoMensaje->setAlignment(Qt::AlignCenter);
    textoMensaje->setStyleSheet("color:#ffffff; font-family:Consolas; font-size:15px;"
                                "background-color:rgba(16, 24, 56, 240); border:4px solid #f0c030; padding:4px;");

    connect(botonEntrar, &QPushButton::clicked, this, &PantallaLogin::entrar);
    connect(botonCrear, &QPushButton::clicked, this, &PantallaLogin::crearCuenta);
    connect(botonSalir, &QPushButton::clicked, this, &PantallaLogin::salir);
    // ENTER en la clave es lo mismo que tocar LOGIN
    connect(campoClave, &QLineEdit::returnPressed, this, &PantallaLogin::entrar);

    QHBoxLayout *filaUsuario = new QHBoxLayout();
    filaUsuario->addStretch(1);
    filaUsuario->addWidget(etiquetaUsuario);
    filaUsuario->addWidget(campoUsuario);
    filaUsuario->addStretch(1);

    QHBoxLayout *filaClave = new QHBoxLayout();
    filaClave->addStretch(1);
    filaClave->addWidget(etiquetaClave);
    filaClave->addWidget(campoClave);
    filaClave->addStretch(1);

    QHBoxLayout *filaBotones = new QHBoxLayout();
    filaBotones->setSpacing(14);
    filaBotones->addStretch(1);
    filaBotones->addWidget(botonEntrar);
    filaBotones->addWidget(botonCrear);
    filaBotones->addStretch(1);

    QVBoxLayout *disposicionVertical = new QVBoxLayout(this);
    disposicionVertical->setContentsMargins(0, 10, 0, 10);
    disposicionVertical->setSpacing(10);
    disposicionVertical->addStretch(1);
    disposicionVertical->addWidget(logoDelJuego, 0, Qt::AlignHCenter);
    disposicionVertical->addLayout(filaUsuario);
    disposicionVertical->addLayout(filaClave);
    disposicionVertical->addLayout(filaBotones);
    disposicionVertical->addWidget(textoMensaje, 0, Qt::AlignHCenter);
    disposicionVertical->addWidget(botonSalir, 0, Qt::AlignHCenter);
    disposicionVertical->addStretch(1);

    actualizar();
}

// Cada vez que se abre: la clave vacia y el usuario de la ultima cuenta que entro (jugador.txt)
void PantallaLogin::actualizar(){
    campoClave->clear();
    campoUsuario->clear();
    QString ultimo = archivos.leerUltimoJugador();
    if(archivos.buscarCuenta(ultimo) != ""){
        campoUsuario->setText(ultimo);
    }
    textoMensaje->setText("Entra con tu cuenta o crea una nueva.");
    if(campoUsuario->text().isEmpty()){
        campoUsuario->setFocus();
    } else {
        campoClave->setFocus();
    }
}

// El usuario es tambien el nombre de su carpeta: solo letras sin tilde y numeros, de 3 a 12
bool PantallaLogin::usuarioValido(const QString &usuario) const{
    if(usuario.length() < 3){
        return false;
    }
    if(usuario.length() > 12){
        return false;
    }
    for(int i = 0; i < usuario.length(); i++){
        QChar letra = usuario[i];
        bool sirve = false;
        if(letra >= 'a' && letra <= 'z'){
            sirve = true;
        }
        if(letra >= 'A' && letra <= 'Z'){
            sirve = true;
        }
        if(letra >= '0' && letra <= '9'){
            sirve = true;
        }
        if(!sirve){
            return false;
        }
    }
    return true;
}

// LOGIN: la cuenta tiene que existir y la clave tiene que coincidir con la guardada
void PantallaLogin::entrar(){
    QString usuario = campoUsuario->text().trimmed();
    QString clave = campoClave->text();
    if(usuario.isEmpty()){
        textoMensaje->setText("Escribe tu usuario.");
        return;
    }
    if(clave.isEmpty()){
        textoMensaje->setText("Escribe tu clave.");
        return;
    }

    // Se usa el nombre como se guardo (por ejemplo "Ana" aunque se escriba "ANA")
    QString nombreGuardado = archivos.buscarCuenta(usuario);
    if(nombreGuardado == ""){
        textoMensaje->setText("No existe la cuenta " + usuario + ". Toca REGISTER para crearla.");
        return;
    }
    if(!archivos.revisarClave(nombreGuardado, clave)){
        textoMensaje->setText("La clave no es correcta.");
        campoClave->clear();
        return;
    }
    campoClave->clear();
    archivos.guardarUltimoJugador(nombreGuardado);
    emit sesionIniciada(nombreGuardado);
}

// REGISTER: usuario valido y libre, y una clave de 4 o mas caracteres; despues entra de una vez
void PantallaLogin::crearCuenta(){
    QString usuario = campoUsuario->text().trimmed();
    QString clave = campoClave->text();
    if(!usuarioValido(usuario)){
        textoMensaje->setText("El usuario debe tener de 3 a 12 letras o numeros (sin tildes ni espacios).");
        return;
    }
    if(clave.length() < 4){
        textoMensaje->setText("La clave debe tener 4 caracteres o mas.");
        return;
    }
    if(archivos.buscarCuenta(usuario) != ""){
        textoMensaje->setText("El usuario " + usuario + " ya existe. Escribe tu clave y toca LOGIN.");
        return;
    }
    if(!archivos.crearCuenta(usuario, clave)){
        textoMensaje->setText("No se pudo guardar la cuenta.");
        return;
    }
    campoClave->clear();
    archivos.guardarUltimoJugador(usuario);
    emit sesionIniciada(usuario);
}

void PantallaLogin::paintEvent(QPaintEvent *){
    QPainter pintor(this);
    pintor.fillRect(rect(), colorCielo);
    pintor.drawPixmap(0, height() - imagenFondo.height(), imagenFondo);
}
