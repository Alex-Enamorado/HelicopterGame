#include <QApplication>
#include "VentanaPrincipal.h"

using namespace std;

int main(int argc, char *argv[]){
    QApplication aplicacion(argc, argv);

    VentanaPrincipal ventanaPrincipal;
    ventanaPrincipal.show();

    return aplicacion.exec();
}
