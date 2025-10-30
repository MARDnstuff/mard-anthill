#include "soldier_ant.h"

Soldier_Ant::Soldier_Ant(unsigned int _row, unsigned int _column, unsigned int _ID): Ant(_row, _column, _ID){
    qDebug() << "[SOLDIER]";
    this->Ant_type = "SOLDIER";
    this->antColor = qRgb(255, 0, 0); // rojo;
    this->backgroundColor = qRgb(255, 153, 102); // naranja claro
    setShapeMx(this->direction);
}

std::vector<std::vector<unsigned int> > Soldier_Ant::getShapeMx(){
    return this->shapeMx;
}

void Soldier_Ant::setShapeMx(unsigned int opc){
    switch (opc) {
        case 0:{
            this->shapeMx = this->shapeMx_right;
            break;
        }
        case 1:{
            this->shapeMx = this->shapeMx_up;
            break;
        }
        case 2:{
            this->shapeMx = this->shapeMx_left;
            break;
        }
        case 3:{
            this->shapeMx = this->shapeMx_down;
            break;
        }

        default:
            qDebug() << Q_FUNC_INFO << " ERROR";
            break;
}//switch
}

QRgb Soldier_Ant::getAntColor(){
    return this->antColor;
}

void Soldier_Ant::setAntColor(QRgb _antColor){
    this->antColor = _antColor;
}

QRgb Soldier_Ant::getBackgroundColor(){
    return this->backgroundColor;
}

void Soldier_Ant::setBackgroundColor(QRgb _backgroundColor){
    this->backgroundColor = _backgroundColor;
}

float Soldier_Ant::getProbability(){
    return this->probability;
}

void Soldier_Ant::setProbability(float _probability){
    this->probability = _probability;
}


