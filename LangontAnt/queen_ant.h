#ifndef QUEEN_ANT_H
#define QUEEN_ANT_H

#include "ant.h"
#include <QColor>
#include <QDebug>
#include <random>
#include <QtMath>

class Queen_Ant : public Ant{

private:

    //Matriz que dicta la forma de la reina
    std::vector<std::vector<unsigned int>> shapeMx{{0,0,0}, {0,0,0}, {0,0,0}};

    //Formas conforme a su direccion
    //(0 - derecha / 1 - arriba / 2 - izquierda / 3 - abajo)
    std::vector<std::vector<unsigned int>> shapeMx_up{{0,1,0}, {1,0,1}, {0,0,0}}; //1
    std::vector<std::vector<unsigned int>> shapeMx_right{{0,1,0}, {0,0,1}, {0,1,0}}; //0
    std::vector<std::vector<unsigned int>> shapeMx_down{{0,0,0}, {1,0,1}, {0,1,0}}; //3
    std::vector<std::vector<unsigned int>> shapeMx_left{{0,1,0}, {1,0,0}, {0,1,0}}; //2

    //Color de la hormiga (1)
    QRgb antColor;

    //Color del fondo de la hormiga (0)
    QRgb backgroundColor;

    //Probabilidad de aparicion
    float probability = 0.01;

public:
    //Constructor
    Queen_Ant(unsigned int _row, unsigned int _column, unsigned int _ID);

    //Regresa la matriz de la forma
    std::vector<std::vector<unsigned int>> getShapeMx();

    //Establece la matriz
    void setShapeMx(unsigned int opc);

    //Regresa el color de la hormiga
    QRgb getAntColor();

    //Establece el color de la hormiga
    void setAntColor(QRgb _antColor);

    //Regresa el color del fondo de la hormiga
    QRgb getBackgroundColor();

    //Establece el color del fondo de la hormiga
    void setBackgroundColor(QRgb _backgroundColor);

    //Regresa la probabilidad de aparicion de la reina
    float getProbability();

    //Establece la probabilidad de aparacion de la reina
    void setProbability(float _probability);

    /* ----  FUNCIONES DE INTERACCIÓN ---- */

    //Verifica la posición en la que se encuentran (True - InterPlay prcede)
    bool isInFront_QUEEN(Queen_Ant otherQueen);

    //Interacción entre reinas (True - vive this  y muere OtherQueen)
    bool InterPlay_QUEENS(Queen_Ant otherQueen);


};

#endif // QUEEN_ANT_H
