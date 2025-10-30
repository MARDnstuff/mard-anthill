#include "queen_ant.h"

Queen_Ant::Queen_Ant(unsigned int _row, unsigned int _column, unsigned int _ID): Ant(_row, _column, _ID){
    qDebug() << "[QUEEN]";
    this->Ant_type = "QUEEN";
    this->antColor = qRgb(0, 255, 0); // verde;
    this->backgroundColor = qRgb(192, 192, 192); // gris
    setShapeMx(this->direction);
}

std::vector<std::vector<unsigned int>> Queen_Ant::getShapeMx(){
    return this->shapeMx;
}

void Queen_Ant::setShapeMx(unsigned int opc){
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

QRgb Queen_Ant::getAntColor(){
    return this->antColor;
}

void Queen_Ant::setAntColor(QRgb _antColor){
    this->antColor = _antColor;
}

QRgb Queen_Ant::getBackgroundColor(){
    return this->backgroundColor;
}

void Queen_Ant::setBackgroundColor(QRgb _backgroundColor){
    this->backgroundColor = _backgroundColor;
}

float Queen_Ant::getProbability(){
    return this->probability;
}

void Queen_Ant::setProbability(float _probability){
    this->probability = _probability;
}

bool Queen_Ant::isInFront_QUEEN(Queen_Ant otherQueen){
    //(0 - derecha / 1 - arriba / 2 - izquierda / 3 - abajo)

    //qDebug() << "--> " << this->direction;
    if(this->direction == 0 && otherQueen.getDirection() == 2){
        return true;
    }else if(this->direction == 1 && otherQueen.getDirection() == 3){
        return true;
    }else{
        return false;
    }//if-else
}

bool Queen_Ant::InterPlay_QUEENS(Queen_Ant otherQueen){
    //50% de probabilidad para vivir si ambias tienen la misma edad
    // pero si una de las homrigas reinas tinee una edad màs avanzada >60
    // entonces su probabilidad de seguir baja al 20%

    //True -- vive this
    //False -- muere otherQueen

    unsigned int differenceAge =  qFabs(this->Age - otherQueen.getAge());
    float liveProbability = 0.50;
    std::random_device liveOrDie;
    std::uniform_real_distribution<float> distribution_Queen(0.00,1.00);
    float num_sp = distribution_Queen(liveOrDie);

    if(differenceAge > 20){
        liveProbability = 0.20;
    }//if

    if(num_sp >= 0.00 && num_sp <= liveProbability){
        return true;
    }else{
        return false;
    }//if-else

}



