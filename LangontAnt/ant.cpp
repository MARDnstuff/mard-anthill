#include "ant.h"

//mantener positivo
int positive(int n, int size){
    if(n < 0 ){
        int pos_n = n*(-1);
        int res = size - (pos_n%size);
        return res;
    }else{
        return n;
    }//if-else

}

Ant::Ant(unsigned int _row, unsigned int _column, unsigned int _ID){
    std::random_device rd;
    this->Age = 0;
    this->alive = true;
    this->row = _row;
    this->column = _column;
    this->Ant_ID = _ID;
    this->direction = rd()%4;
}

unsigned int Ant::getID(){
    return this->Ant_ID;
}

std::string Ant::getAntType(){
    return this->Ant_type;
}

bool Ant::isAlive(){
    if(this->Age > 80){
        this->alive = false;
    }//if
    return this->alive;
}

void Ant::setAlive(bool status){
    this->alive = status;
}

unsigned int Ant::getAge(){
    return this->Age;
}

void Ant::increaseAge(){
    this->Age++;
}

void Ant::setAge(unsigned int _age){
    this->Age = _age;
}

unsigned int Ant::getRow(){
    return this->row;
}

void Ant::setRow(unsigned int _row){
    this->row = _row;
}

unsigned int Ant::getColumn(){
return this->column;
}

void Ant::setColumn(unsigned int _column){
    this->column = _column;
}

unsigned int Ant::getDirection(){
    return this->direction;
}

void Ant::setDirection(unsigned int _direction){
    this->direction = _direction;
}

void Ant::turnAnt_clockwise(){
    //(0 - derecha / 1 - arriba / 2 - izquierda / 3 - abajo)

    switch (this->direction) {
        case 0:{// derecha
            this->direction = 3;
            break;
        }
        case 1:{//arriba
            this->direction = 0;
            break;
        }
        case 2:{//izquierda
            this->direction = 1;
            break;
        }
        case 3:{//abajo
            this->direction = 2;
            break;
        }
        default:
            break;
    }//switch
}

void Ant::turnAnt_cclockwise(){
    //(0 - derecha / 1 - arriba / 2 - izquierda / 3 - abajo)

    switch (this->direction) {
        case 0:{// derecha
            this->direction = 1;
            break;
        }
        case 1:{//arriba
            this->direction = 2;
            break;
        }
        case 2:{//izquierda
            this->direction = 3;
            break;
        }
        case 3:{//abajo
            this->direction = 0;
            break;
        }
        default:
            break;
    }//switch
}

void Ant::moveAnt(unsigned int _sizeMx){
    //(0 - derecha / 1 - arriba / 2 - izquierda / 3 - abajo)

    //qDebug() << "--> " << this->direction;
    switch (this->direction) {
        case 0:{// derecha
            this->column = (this->column + 1)%_sizeMx;
            break;
        }
        case 1:{//arriba
            this->row = positive(this->row - 1,_sizeMx)%_sizeMx;
            break;
        }
        case 2:{//izquierda
            this->column = positive(this->column - 1,_sizeMx)%_sizeMx;
            break;
        }
        case 3:{//abajo
            this->row = (this->row + 1)%_sizeMx;
            break;
        }
        default:
            break;
    }//switch

    //qDebug() << this->row << " <-->" << this->column;
}

std::tuple<unsigned int, unsigned int> Ant::simulateMoveAnt(unsigned int _sizeMx, unsigned int _newDir){
    //(0 - derecha / 1 - arriba / 2 - izquierda / 3 - abajo)

    //qDebug() << "--> " << this->direction;
    switch (_newDir) {
        case 0:{// derecha
            unsigned int _column = (this->column + 1)%_sizeMx;
            return std::make_tuple(this->row, _column);
        }
        case 1:{//arriba
            unsigned int _row = positive(this->row - 1,_sizeMx)%_sizeMx;
            return std::make_tuple(_row, this->column);
        }
        case 2:{//izquierda
            unsigned int _column = positive(this->column - 1,_sizeMx)%_sizeMx;
            return std::make_tuple(this->row, _column);
        }
        case 3:{//abajo
            unsigned int _row = (this->row + 1)%_sizeMx;
            return std::make_tuple(_row, this->column);
        }
        default:
            return std::make_tuple(-1,-1);
    }//switch

}


