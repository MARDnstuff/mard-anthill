#ifndef ANT_H
#define ANT_H

#include <random>
#include <QDebug>
#include <tuple>
#include <string>

class Ant{

protected:

    //Identifcador de la hormiga
    unsigned int Ant_ID;

    //Identificador del tipo de hormiga
    std::string Ant_type;

    //Estdo actual
    bool alive;

    //Edad
    unsigned int Age;

    //Posicion en Matriz
    unsigned int row;
    unsigned int column;

    //Orientacion de la hormiga (0 - derecha / 1 - arriba / 2 - izquierda / 3 - abajo)
    unsigned int direction;

public:
    //Constructor
    Ant(unsigned int _row, unsigned int _column, unsigned int _ID);

    //Regresa el ID actual de la hormiga
    unsigned int getID();

    //Regresa el tipo de hormiga
    std::string getAntType();

    //Regresa el estado de la hormiga (false - muerta / true - viva)
    bool isAlive();

    //Establece el estado de la hormiga (false - muerta / true - viva)
    void setAlive(bool status);

    //Regresa la edad actual de la hormiga
    unsigned int getAge();

    //Aumenta la edad de la hormiga una unidad
    void increaseAge();

    //Establece la edad de la hormiga
    void setAge(unsigned int _age);

    //Regresa la fila actual de la posicion dentro del hormiguero
    unsigned int getRow();

    //Establece la fila de la posicion dentro del hormiguero
    void setRow(unsigned int _row);

    //Regresa la columna actual de la posicion dentro del hormiguero
    unsigned int getColumn();

    //Establece la columna de la posicion dentro del hormiguero
    void setColumn(unsigned int _column);

    //Regresa la orientacion actual de la hormiga
    unsigned int getDirection();

    //Establece la orientacion de la hormiga
    void setDirection(unsigned int _direction);

    //Gira la hormiga 90º clockwise
    void turnAnt_clockwise();

    //Gira la hormiga 90º counter-clockwise
    void turnAnt_cclockwise();

    //Mueve a la hormiga una unidad hacia la direccion actual
    void moveAnt(unsigned int _sizeMx);

    //Simula movimiento de la hormiga y regresa su futuro posicion
    std::tuple<unsigned int, unsigned int> simulateMoveAnt(unsigned int _sizeMx, unsigned int _newDir);
};

#endif // ANT_H
