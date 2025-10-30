#include "worker_ant.h"

Worker_Ant::Worker_Ant(unsigned int _row, unsigned int _column, unsigned int _ID): Ant(_row, _column, _ID){
    qDebug() << "[WORKER]";
    this->Ant_type = "WORKER";
    this->antColor = qRgb(102, 0, 255); // morado;
    this->backgroundColor = qRgb(153, 153, 255); // morado claro
    setShapeMx(this->direction);
}

std::vector<std::vector<unsigned int> > Worker_Ant::getShapeMx(){
    return this->shapeMx;
}

void Worker_Ant::setShapeMx(unsigned int opc){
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

QRgb Worker_Ant::getAntColor(){
    return this->antColor;
}

void Worker_Ant::setAntColor(QRgb _antColor){
    this->antColor = _antColor;
}

QRgb Worker_Ant::getBackgroundColor(){
    return this->backgroundColor;
}

void Worker_Ant::setBackgroundColor(QRgb _backgroundColor){
    this->backgroundColor = _backgroundColor;
}

float Worker_Ant::getProbability(){
    return this->probability;
}

void Worker_Ant::setProbability(float _probability){
    this->probability = _probability;
}


