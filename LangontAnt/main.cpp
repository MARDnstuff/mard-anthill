#include "widget.h"

#include <QApplication>

/* ***************************************
 *  PROYECTO: Langton's Ant              *
 *  Autor: Marco Antonio Reséndiz Díaz   *
 *  version: 1.0                         *
 *  Fecha: 26/12/2022                    *
 * ***************************************
*/

int main(int argc, char *argv[]){

    QApplication a(argc, argv);
    Widget w;
    w.show();
    return a.exec();

    /*
     * NOTAS 12 enero 2023
     * - Falta implementar los colores, archivo y graficas,
    */

}//main
