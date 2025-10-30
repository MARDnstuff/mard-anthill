#include "breeder_ant.h"

Breeder_Ant::Breeder_Ant(unsigned int _row, unsigned int _column, unsigned int _ID): Ant(_row, _column, _ID){
    qDebug() << "[BREEDER]";
    this->antColor = qRgb(255, 0, 255); // rosa;
    this->backgroundColor = qRgb(255, 204, 255); // rosa claro
    this->Ant_type = "BREEDER";
    setShapeMx(this->direction);
}

std::vector<std::vector<unsigned int> > Breeder_Ant::getShapeMx(){
    return this->shapeMx;
}

void Breeder_Ant::setShapeMx(unsigned int opc){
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

QRgb Breeder_Ant::getAntColor(){
    return this->antColor;
}

void Breeder_Ant::setAntColor(QRgb _antColor){
    this->antColor = _antColor;
}

QRgb Breeder_Ant::getBackgroundColor(){
    return this->backgroundColor;
}

void Breeder_Ant::setBackgroundColor(QRgb _backgroundColor){
    this->backgroundColor = _backgroundColor;
}

float Breeder_Ant::getProbability(){
    return this->probability;
}

void Breeder_Ant::setProbability(float _probability){
    this->probability = _probability;
}

bool Breeder_Ant::isInFront_BREEDERS(Breeder_Ant otherAnt){
    //(0 - derecha / 1 - arriba / 2 - izquierda / 3 - abajo)

    //qDebug() << "--> " << this->direction;
    if(this->direction == 0 && otherAnt.getDirection() == 2){
        return true;
    }else if(this->direction == 1 && otherAnt.getDirection() == 3){
        return true;
    }else{
        return false;
    }//if-else
}









