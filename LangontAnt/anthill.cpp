#include "anthill.h"



AntHill::AntHill(){
    this->aliveAnts = this->queenAnts.size() + this->soldierAnts.size() + this->soldierAnts.size() + this->workerAnts.size();
    this->generation = 0;
    this->deathsCounter_general = 0;
    this->birthsCount = 0;
    this->trace = false;
}

void AntHill::buildAnthillRandomly(unsigned int _sizeAntHill){
    qDebug() << Q_FUNC_INFO;

    //Obtencion de numero aleatorio
    std::random_device numRandom;
    std::uniform_real_distribution<float> distribution_elements(0.00,1.00);
    std::uniform_real_distribution<float> distribution_space(0.00,1.00);


    for(unsigned int i = 0; i < _sizeAntHill; i++){
        for(unsigned int j = 0; j < _sizeAntHill; j++){
            //qDebug() << "Working ... " << i << " " << j;
            float num_sp = distribution_elements(numRandom);

            if(num_sp >= 0.00 && num_sp <= 0.5){
                //Asignacion aleatoria de agentes
                float num = distribution_elements(numRandom);

                if(num >= 0.00 && num <= 0.01){//Queen

                    Queen_Ant myqueen = Queen_Ant(i,j,this->counterID);
                    myqueen.setAge(numRandom()%80);
                    myqueen.setDirection(numRandom()%4);
                    myqueen.setShapeMx(myqueen.getDirection());
                    this->queenAnts.insert(std::pair<unsigned int,Queen_Ant>(this->counterID, myqueen));
                    this->counterID++;

                }else if(num > 0.01 && num <= 0.20){//Breeders

                    Breeder_Ant mybreeder = Breeder_Ant(i,j,this->counterID);
                    mybreeder.setAge(numRandom()%80);
                    mybreeder.setDirection(numRandom()%4);
                    mybreeder.setShapeMx(mybreeder.getDirection());
                    this->breederAnts.insert(std::pair<unsigned int,Breeder_Ant>(this->counterID, mybreeder));
                    this->counterID++;

                }else if(num > 0.20 && num <= 0.55){//Soldiers

                    Soldier_Ant mysoldier = Soldier_Ant(i,j,this->counterID);
                    mysoldier.setAge(numRandom()%80);
                    mysoldier.setDirection(numRandom()%4);
                    mysoldier.setShapeMx(mysoldier.getDirection());
                    this->soldierAnts.insert(std::pair<unsigned int,Soldier_Ant>(this->counterID, mysoldier));
                    this->counterID++;

                }else if(num > 0.55 && num <= 1.00){//Workers

                    Worker_Ant myworker = Worker_Ant(i,j,this->counterID);
                    myworker.setAge(numRandom()%80);
                    myworker.setDirection(numRandom()%4);
                    myworker.setShapeMx(myworker.getDirection());
                    this->workerAnts.insert(std::pair<unsigned int,Worker_Ant>(this->counterID, myworker));
                    this->counterID++;

                }//if-else

            }else{
                continue;
            }//if-else
        }//for
    }//for

    qDebug() << "Distribution completed";

    std::tuple<unsigned int, unsigned int> e;
    e = std::make_tuple(this->generation, this->aliveAnts);
    this->DensityInfo.push_back(e);

}

unsigned int AntHill::getSizeAntHill(){
    return this->sizeAntHill;
}

void AntHill::setSizeAntHill(unsigned int _sizeAntHill){
    this->sizeAntHill = _sizeAntHill;
}

void AntHill::setMx(unsigned int _sizeAntHill){
    qDebug() << Q_FUNC_INFO;

    //Incializa espacio en cero, debe colocar hormigas conforme
    // a su probabilidad

    this->sizeAntHill = _sizeAntHill;



    for(int i = 0; i < this->sizeAntHill; i++){
        //Vector fila vacio
        std::vector<std::tuple<bool,int>> fila;
        for(int j = 0; j < this->sizeAntHill; j++){
            //Incializamos
            fila.push_back(std::make_tuple(false,-1));
        }//for
        this->mainMx.push_back(fila);
    }//for

    //qDebug() <<"[1]";

    //Rellenado de imgaen
    this->imgMx = QImage(this->sizeAntHill*3,this->sizeAntHill*3,QImage::Format_RGB32);
    this->imgMx.fill(QColor::fromRgb(this->white_color));

    //Colocacion de hormigas
    //qDebug() <<"[2]";

    //Queen
    if(!queenAnts.empty()){
        std::map<unsigned, Queen_Ant>::iterator it_queen = this->queenAnts.begin();

        while(it_queen != this->queenAnts.end()){
            std::get<1>(this->mainMx.at(this->queenAnts.at(it_queen->first).getRow()).at(this->queenAnts.at(it_queen->first).getColumn()))
                        = this->queenAnts.at(it_queen->first).getID();
            paintAntShape(this->queenAnts.at(it_queen->first).getRow(), this->queenAnts.at(it_queen->first).getColumn(), this->queenAnts.at(it_queen->first).getShapeMx()
                          , this->queenAnts.at(it_queen->first).getAntColor(), this->queenAnts.at(it_queen->first).getBackgroundColor());
            qDebug() << "dir:" << this->queenAnts.at(it_queen->first).getDirection();
            ++it_queen;
        }//while
    }//if
    //qDebug() <<"[3]";

    //Breeders
    if(!breederAnts.empty()){
        std::map<unsigned, Breeder_Ant>::iterator it_breeder = this->breederAnts.begin();

        while(it_breeder != this->breederAnts.end()){
            std::get<1>(this->mainMx.at(this->breederAnts.at(it_breeder->first).getRow()).at(this->breederAnts.at(it_breeder->first).getColumn()))
                        = this->breederAnts.at(it_breeder->first).getID();
            paintAntShape(this->breederAnts.at(it_breeder->first).getRow(), this->breederAnts.at(it_breeder->first).getColumn(), this->breederAnts.at(it_breeder->first).getShapeMx()
                          , this->breederAnts.at(it_breeder->first).getAntColor(), this->breederAnts.at(it_breeder->first).getBackgroundColor());
            //qDebug() << "dir:" << this->breederAnts.at(it_breeder->first).getDirection();
            ++it_breeder;
        }//while
    }//if
    //qDebug() <<"[4]";



    //Soldiers
    if(!soldierAnts.empty()){
        std::map<unsigned, Soldier_Ant>::iterator it_soldier = this->soldierAnts.begin();

        while(it_soldier != this->soldierAnts.end()){
            std::get<1>(this->mainMx.at(this->soldierAnts.at(it_soldier->first).getRow()).at(this->soldierAnts.at(it_soldier->first).getColumn()))
                        = this->soldierAnts.at(it_soldier->first).getID();
            paintAntShape(this->soldierAnts.at(it_soldier->first).getRow(), this->soldierAnts.at(it_soldier->first).getColumn(), this->soldierAnts.at(it_soldier->first).getShapeMx()
                          , this->soldierAnts.at(it_soldier->first).getAntColor(), this->soldierAnts.at(it_soldier->first).getBackgroundColor());
            //qDebug() << "dir:" << this->soldierAnts.at(it_soldier->first).getDirection();
            ++it_soldier;
        }//while
    }//if
    //qDebug() <<"[5]";

    //Workers
    if(!workerAnts.empty()){
        std::map<unsigned, Worker_Ant>::iterator it_worker = this->workerAnts.begin();

        while(it_worker != this->workerAnts.end()){
            std::get<1>(this->mainMx.at(this->workerAnts.at(it_worker->first).getRow()).at(this->workerAnts.at(it_worker->first).getColumn()))
                        = this->workerAnts.at(it_worker->first).getID();
            paintAntShape(this->workerAnts.at(it_worker->first).getRow(), this->workerAnts.at(it_worker->first).getColumn(), this->workerAnts.at(it_worker->first).getShapeMx()
                          , this->workerAnts.at(it_worker->first).getAntColor(), this->workerAnts.at(it_worker->first).getBackgroundColor());
            //qDebug() << "dir:" << this->workerAnts.at(it_worker->first).getDirection();
            ++it_worker;
        }//while

    }//if

    //qDebug() <<"[6]";



   this->update();

}

std::vector<std::vector<std::tuple<bool, int>>> AntHill::getMx(){
    return this->mainMx;
}

unsigned int AntHill::getAliveAnts(){
    this->aliveAnts = this->queenAnts.size() + this->breederAnts.size() + this->soldierAnts.size() + this->workerAnts.size();
    return this->aliveAnts;
}

unsigned int AntHill::getGeneration(){
    return this->generation;
}

void AntHill::restartGeneration(){
    this->generation = 0;
}

void AntHill::enableTrace(bool _opc){
    this->trace = _opc;
}

QRectF AntHill::boundingRect() const{
    //qDebug() << Q_FUNC_INFO;
    return QRect(0,0,200,200);
}

void AntHill::paint(QPainter *painter, const QStyleOptionGraphicsItem *item, QWidget *widget){
    //qDebug() << Q_FUNC_INFO;
    QRectF rec = boundingRect();
    painter->drawImage(rec,this->imgMx);
    scene()->update();
}

void AntHill::paintAntShape(unsigned int _row, unsigned int _column, std::vector<std::vector<unsigned int> > _shapeMx, QRgb _antColor, QRgb _backgroundColor){
    unsigned int inf_limit = _row*3, h = 0,k = 0;
    unsigned int sup_limit = _column*3;

    for(unsigned int i = inf_limit; i < inf_limit+3; i++ ,h++){
        for(unsigned int j = sup_limit; j < sup_limit+3; j++, k++){
            if(_shapeMx.at(h).at(k) == 0){
                this->imgMx.setPixel(j,i,_backgroundColor);
            }else{
               this->imgMx.setPixel(j,i,_antColor);
            }//if-else

        }//for
        k = 0;
    }//for
    this->update();

}

void AntHill::paintAntTrace(unsigned int _row, unsigned int _column, QRgb _backgroundColor){
    //qDebug() << Q_FUNC_INFO;
    unsigned int inf_limit = _row*3, sup_limit = _column*3;

    for(unsigned int i = inf_limit; i < inf_limit+3; i++){
        for(unsigned int j = sup_limit; j < sup_limit+3; j++){
               this->imgMx.setPixel(j,i,_backgroundColor);

        }//for
    }//for
    this->update();
}

bool AntHill::isOccupied(std::tuple<unsigned int, unsigned int> _tempMoveAnt){
    unsigned int _row = std::get<0>(_tempMoveAnt);
    unsigned int _column = std::get<1>(_tempMoveAnt);
    if(std::get<1>(this->mainMx.at(_row).at(_column)) == -1){
        return false;
    }else{
        return true;
    }//if-else
}

bool AntHill::saveFile(std::string _fileName){

    qDebug(Q_FUNC_INFO);

    std::ofstream archivoNuevo(_fileName, std::ios::out);
    if(!archivoNuevo){
        std::cerr<<"File cannot be opened"<<std::endl;
        return false;
    }//if

    char s2 = ',', s3 = ';';

    //Guardando size
    archivoNuevo << this->sizeAntHill;
    archivoNuevo<<std::endl;

    //Saving QUEENS
    std::map<unsigned, Queen_Ant>::iterator it_q = this->queenAnts.begin();
    while(it_q != this->queenAnts.end()){
        archivoNuevo << this->queenAnts.at(it_q->first).getAntType() << " "
                     << this->queenAnts.at(it_q->first).getAge() << " "
                     << this->queenAnts.at(it_q->first).getRow() << " "
                     << this->queenAnts.at(it_q->first).getColumn()<< " "
                     << this->queenAnts.at(it_q->first).getDirection() << std::endl;
        ++it_q;
    }//while

    //Saving BREEDER
    std::map<unsigned, Breeder_Ant>::iterator it_b = this->breederAnts.begin();
    while(it_b != this->breederAnts.end()){
        archivoNuevo << this->breederAnts.at(it_b->first).getAntType() << " "
                     << this->breederAnts.at(it_b->first).getAge() << " "
                     << this->breederAnts.at(it_b->first).getRow() << " "
                     << this->breederAnts.at(it_b->first).getColumn()<< " "
                     << this->breederAnts.at(it_b->first).getDirection() << std::endl;
        ++it_b;
    }//while

    //Saving SOLDIER
    std::map<unsigned, Soldier_Ant>::iterator it_s = this->soldierAnts.begin();
    while(it_s != this->soldierAnts.end()){
        archivoNuevo << this->soldierAnts.at(it_s->first).getAntType() << " "
                     << this->soldierAnts.at(it_s->first).getAge() << " "
                     << this->soldierAnts.at(it_s->first).getRow() << " "
                     << this->soldierAnts.at(it_s->first).getColumn()<< " "
                     << this->soldierAnts.at(it_s->first).getDirection() << std::endl;
        ++it_s;
    }//while

    //Saving
    std::map<unsigned, Worker_Ant>::iterator it_w = this->workerAnts.begin();
    while(it_w != this->workerAnts.end()){
        archivoNuevo << this->workerAnts.at(it_w->first).getAntType() << " "
                     << this->workerAnts.at(it_w->first).getAge() << " "
                     << this->workerAnts.at(it_w->first).getRow() << " "
                     << this->workerAnts.at(it_w->first).getColumn()<< " "
                     << this->workerAnts.at(it_w->first).getDirection() << std::endl;
        ++it_w;
    }//while

    return true;
}

bool AntHill::loadFile(QString _fileName){

    this->queenAnts.clear();
    this->breederAnts.clear();
    this->soldierAnts.clear();
    this->workerAnts.clear();

    QFile file(_fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);

    unsigned int newSize = in.readLine().toUInt();
    this->sizeAntHill = newSize;

    while(!in.atEnd()){
        QString line = in.readLine();
        QStringList list = line.split(QLatin1Char(' '), Qt::SkipEmptyParts);

        qDebug() << list;

        if(list.at(0) == "QUEEN"){
            Queen_Ant myqueen = Queen_Ant(list.at(2).toUInt(), list.at(3).toUInt(), this->counterID);
            myqueen.setAge(list.at(1).toUInt());
            myqueen.setDirection(list.at(4).toUInt());
            myqueen.setShapeMx(myqueen.getDirection());
            this->queenAnts.insert(std::pair<unsigned int,Queen_Ant>(this->counterID, myqueen));
            this->counterID++;

        }else if(list.at(0) == "BREEDER"){
            Breeder_Ant mybreeder = Breeder_Ant(list.at(2).toUInt(),list.at(3).toUInt(),this->counterID);
            mybreeder.setAge(list.at(1).toUInt());
            mybreeder.setDirection(list.at(4).toUInt());
            mybreeder.setShapeMx(mybreeder.getDirection());
            this->breederAnts.insert(std::pair<unsigned int,Breeder_Ant>(this->counterID, mybreeder));
            this->counterID++;

        }else if(list.at(0) == "SOLDIER"){
            Soldier_Ant mysoldier = Soldier_Ant(list.at(2).toUInt(),list.at(3).toUInt(),this->counterID);
            mysoldier.setAge(list.at(1).toUInt());
            mysoldier.setDirection(list.at(4).toUInt());
            mysoldier.setShapeMx(mysoldier.getDirection());
            this->soldierAnts.insert(std::pair<unsigned int,Soldier_Ant>(this->counterID, mysoldier));
            this->counterID++;

        }else{
            Worker_Ant myworker = Worker_Ant(list.at(2).toUInt(),list.at(3).toUInt(),this->counterID);
            myworker.setAge(list.at(1).toUInt());
            myworker.setDirection(list.at(4).toUInt());
            myworker.setShapeMx(myworker.getDirection());
            this->workerAnts.insert(std::pair<unsigned int,Worker_Ant>(this->counterID, myworker));
            this->counterID++;

        }//if-else


    }//while

    return true;
}

unsigned int AntHill::positive(unsigned int n){

    if(n < 0 ){
        int pos_n = n*(-1);
        int res = this->sizeAntHill - (pos_n%this->sizeAntHill);
        return res;
    }else{
        return n;
    }//if-else
}

std::string AntHill::IdentifyAnt(unsigned int AntID){
    qDebug() << Q_FUNC_INFO;
    //map.count
    if(this->queenAnts.count(AntID) != 0){
        return "QUEEN";
    }else if(this->breederAnts.count(AntID) != 0){
        return "BREEDER";
    }else if(this->soldierAnts.count(AntID) != 0){
        return "SOLDIER";
    }else if(this->workerAnts.count(AntID) != 0){
        return "WORKER";
    }//if-else

    return "ERROR";
}

void AntHill::CreateAnt(Breeder_Ant _father, Breeder_Ant _Mother){
    qDebug() << Q_FUNC_INFO;

    std::tuple<unsigned int, unsigned int> coords = std::make_tuple(_Mother.getRow(), (_Mother.getColumn()+1)%this->sizeAntHill);
    std::tuple<unsigned int, unsigned int> coords2 = std::make_tuple(_Mother.getRow(), (positive(_Mother.getColumn()-1))%this->sizeAntHill);
    std::tuple<unsigned int, unsigned int> coords3 = std::make_tuple(positive(_Mother.getRow() - 1)%this->sizeAntHill, _Mother.getColumn());

    bool opc1 = isOccupied(coords), opc2 = isOccupied(coords2), opc3 = isOccupied(coords3);


    if(opc1 || opc2 || opc3){
        unsigned int i ;
        unsigned int j ;

        if(opc1){
            i = std::get<0>(coords)%this->sizeAntHill;
            j = std::get<1>(coords)%this->sizeAntHill;
        }else if(opc2){
            i = std::get<0>(coords2)%this->sizeAntHill;
            j = std::get<1>(coords2)%this->sizeAntHill;
        }else {
            i = std::get<0>(coords3)%this->sizeAntHill;
            j = std::get<1>(coords3)%this->sizeAntHill;
        }//if-else

        std::random_device numRandom;
        std::uniform_real_distribution<float> distribution_elements(0.00,1.00);
        float num = distribution_elements(numRandom);

        qDebug() << "Coords:" << i << " - " << j;

        //Asignacion aleatoria de agentes
        unsigned int actualID = this->counterID;

        if(num >= 0.00 && num <= 0.01){//Queen

            Queen_Ant myqueen = Queen_Ant(i,j,this->counterID);
            myqueen.setAge(0);
            myqueen.setDirection(numRandom()%4);
            this->queenAnts.insert(std::pair<unsigned int,Queen_Ant>(this->counterID, myqueen));
            this->counterID++;

        }else if(num > 0.01 && num <= 0.20){//Breeders

            Breeder_Ant mybreeder = Breeder_Ant(i,j,this->counterID);
            mybreeder.setAge(0);
            mybreeder.setDirection(numRandom()%4);
            this->breederAnts.insert(std::pair<unsigned int,Breeder_Ant>(this->counterID, mybreeder));
            this->counterID++;

        }else if(num > 0.20 && num <= 0.55){//Soldiers

            Soldier_Ant mysoldier = Soldier_Ant(i,j,this->counterID);
            mysoldier.setAge(0);
            mysoldier.setDirection(numRandom()%4);
            this->soldierAnts.insert(std::pair<unsigned int,Soldier_Ant>(this->counterID, mysoldier));
            this->counterID++;

        }else if(num > 0.55 && num <= 1.00){//Workers

            Worker_Ant myworker = Worker_Ant(i,j,this->counterID);
            myworker.setAge(0);
            myworker.setDirection(0);
            this->workerAnts.insert(std::pair<unsigned int,Worker_Ant>(this->counterID, myworker));
            this->counterID++;

        }//if-else

        //qDebug() << "dying here: " << i <<" - " << j;
        std::get<1>(this->mainMx.at(i).at(j)) = actualID;

        qDebug() << "\t |-->New element was added to the AntHill ";

    }else{
        qDebug() << "\t |-->Not enough space ";
    }//if-else
}



void AntHill::Queen_Management(unsigned int sizeMx){
    std::map<unsigned, Queen_Ant>::iterator it_q = this->queenAnts.begin();
    std::vector<unsigned int> death_queen;

    while(it_q != this->queenAnts.end()){
        //qDebug() << "ROW: "<< this->queenAnts.at(i).getRow();
        //Debug() << "COLUMN: "<< this->queenAnts.at(i).getColumn();



        //Death or Survive by Aage <= 80
        this->queenAnts.at(it_q->first).increaseAge();
        if(this->queenAnts.at(it_q->first).getAge() > 80 ){
            death_queen.push_back(it_q->first);
            //qDebug() <<"ID: " << it_q->first;
            ++it_q;
            continue;
        }//if

        //Case: White square
        if(std::get<0>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn())) == 0){

            //turn 90º clockwise
            this->queenAnts.at(it_q->first).turnAnt_clockwise();
            this->queenAnts.at(it_q->first).setShapeMx(this->queenAnts.at(it_q->first).getDirection());


            std::tuple<unsigned int, unsigned int> nextPos = this->queenAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->queenAnts.at(it_q->first).getDirection());



            //Tengo que obtener ID del mainMX

            if(!isOccupied(nextPos)){

                //qDebug() << this->queenAnts.at(it_q->first).getID() << ": [1] - " << "dir: " << this->queenAnts.at(it_q->first).getDirection();

                //flip the color of the square
                std::get<0>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn())) = true;
                std::get<1>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn()))
                        = -1;
                if(this->trace){
                    paintAntTrace(this->queenAnts.at(it_q->first).getRow(), this->queenAnts.at(it_q->first).getColumn(), this->queenAnts.at(it_q->first).getBackgroundColor());
                }else{
                    paintAntTrace(this->queenAnts.at(it_q->first).getRow(), this->queenAnts.at(it_q->first).getColumn(), qRgb(255,255,255));
                }//if-else

                //move forward one unit
                this->queenAnts.at(it_q->first).moveAnt(sizeMx);

            }else{

                std::random_device new_dir;
                unsigned int _newDir = new_dir()%4;
                std::tuple<unsigned int, unsigned int> newPos = this->queenAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir);

                //Colision: Pelea entre reinas

                //Identificamos el tipo hormiga (falta la poscion de las hormigas)
                if(IdentifyAnt(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))) == "QUEEN"
                        && this->queenAnts.at(it_q->first).isInFront_QUEEN(this->queenAnts.at(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))))){
                    qDebug() << "QUEEN BATTLE";
                    //True -- vive this muere otherQueen
                    //False -- vive otherQueen muere this
                    if(this->queenAnts.at(it_q->first).InterPlay_QUEENS(this->queenAnts.at(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))))){
                        //KillingQueen
                        this->queenAnts.erase(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos))));
                        std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos))) = -1;
                        newPos = nextPos;
                        _newDir = this->queenAnts.at(it_q->first).getDirection();
                    }else{
                        death_queen.push_back(it_q->first);
                        ++it_q;
                        continue;
                    }//if-else
                }//if



                if(!isOccupied(newPos)){

                    //qDebug() << this->queenAnts.at(it_q->first).getID() << ": [2]"  << "dir: " << this->queenAnts.at(it_q->first).getDirection();
                    this->queenAnts.at(it_q->first).setDirection(_newDir);
                    this->queenAnts.at(it_q->first).setShapeMx(this->queenAnts.at(it_q->first).getDirection());

                    //flip the color of the square
                    std::get<0>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn())) = true;
                    std::get<1>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn()))
                            = -1;

                    if(this->trace){
                        paintAntTrace(this->queenAnts.at(it_q->first).getRow(), this->queenAnts.at(it_q->first).getColumn(), this->queenAnts.at(it_q->first).getBackgroundColor());
                    }else{
                        paintAntTrace(this->queenAnts.at(it_q->first).getRow(), this->queenAnts.at(it_q->first).getColumn(), qRgb(255,255,255));
                    }//if-else

                    //move forward one unit
                    this->queenAnts.at(it_q->first).moveAnt(sizeMx);
                }else{
                    ++it_q;
                   continue;
                }//if-else


            }//if-else

        }else{//Case: Black square

            //turn 90º counter-clockwise
            this->queenAnts.at(it_q->first).turnAnt_cclockwise();
            this->queenAnts.at(it_q->first).setShapeMx(this->queenAnts.at(it_q->first).getDirection());

            std::tuple<unsigned int, unsigned int> nextPos = this->queenAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->queenAnts.at(it_q->first).getDirection());


            if(!isOccupied(this->queenAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->queenAnts.at(it_q->first).getDirection()))){

                //qDebug() << this->queenAnts.at(it_q->first).getID() << ": [3]"  << "dir: " << this->queenAnts.at(it_q->first).getDirection();

                //flip the color of the square
                std::get<0>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn())) = false;
                std::get<1>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn()))
                        = -1;
                paintAntTrace(this->queenAnts.at(it_q->first).getRow(), this->queenAnts.at(it_q->first).getColumn(), qRgb(255,255,255));

                //move forward one unit
                this->queenAnts.at(it_q->first).moveAnt(sizeMx);

            }else{

                std::random_device new_dir;
                unsigned int _newDir = new_dir()%4;
                std::tuple<unsigned int, unsigned int> newPos = this->queenAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir);

                //Colision: Pelea entre reinas

                //Identificamos el tipo hormiga (falta la poscion de las hormigas)
                if(IdentifyAnt(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))) == "QUEEN"
                        && this->queenAnts.at(it_q->first).isInFront_QUEEN(this->queenAnts.at(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))))){
                    qDebug() << "QUEEN BATTLE";
                    //True -- vive this muere otherQueen
                    //False -- vive otherQueen muere this
                    if(this->queenAnts.at(it_q->first).InterPlay_QUEENS(this->queenAnts.at(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))))){
                        //KillingQueen
                        this->queenAnts.erase(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos))));
                        std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos))) = -1;
                        newPos = nextPos;
                        _newDir = this->queenAnts.at(it_q->first).getDirection();
                    }else{
                        death_queen.push_back(it_q->first);
                        ++it_q;
                        continue;
                    }//if-else
                }//if

                if(!isOccupied(this->queenAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir))){

                    //qDebug() << this->queenAnts.at(it_q->first).getID() << ": [4]" << "dir: " << this->queenAnts.at(it_q->first).getDirection();

                    this->queenAnts.at(it_q->first).setDirection(_newDir);
                    this->queenAnts.at(it_q->first).setShapeMx(this->queenAnts.at(it_q->first).getDirection());

                    //flip the color of the square
                    std::get<0>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn())) = true;
                    std::get<1>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn()))
                            = -1;
                    paintAntTrace(this->queenAnts.at(it_q->first).getRow(), this->queenAnts.at(it_q->first).getColumn(), qRgb(255,255,255));

                    //move forward one unit
                    this->queenAnts.at(it_q->first).moveAnt(sizeMx);
                }else{
                    ++it_q;
                   continue;
                }//if-else


            }//if-else

        }//if-else

        std::get<1>(this->mainMx.at(this->queenAnts.at(it_q->first).getRow()).at(this->queenAnts.at(it_q->first).getColumn()))
                = this->queenAnts.at(it_q->first).getID();

        paintAntShape(this->queenAnts.at(it_q->first).getRow(), this->queenAnts.at(it_q->first).getColumn(), this->queenAnts.at(it_q->first).getShapeMx()
                      , this->queenAnts.at(it_q->first).getAntColor(), this->queenAnts.at(it_q->first).getBackgroundColor());

        ++it_q;

    }//while

    //Killing Queens
    this->deathsCounter_general += death_queen.size();
    for(unsigned int i = 0; i < death_queen.size(); i++){
        //qDebug() << i << ": " << death_queen.at(i);
        std::get<1>(this->mainMx.at(this->queenAnts.at(death_queen.at(i)).getRow()).at(this->queenAnts.at(death_queen.at(i)).getColumn())) = -1;
        paintAntTrace(this->queenAnts.at(death_queen.at(i)).getRow(), this->queenAnts.at(death_queen.at(i)).getColumn(), qRgb(255,255,255));
        this->queenAnts.erase(death_queen.at(i));
    }//for
    death_queen.clear();

}

void AntHill::Breeder_Management(unsigned int sizeMx){
    std::map<unsigned, Breeder_Ant>::iterator it_q = this->breederAnts.begin();
    std::vector<unsigned int> death_breeder;


    while(it_q != this->breederAnts.end()){
        //qDebug() << "ROW: "<< this->breederAnts.at(i).getRow();
        //Debug() << "COLUMN: "<< this->breederAnts.at(i).getColumn();

        //Death or Survive by Aage <= 80
        this->breederAnts.at(it_q->first).increaseAge();
        if(this->breederAnts.at(it_q->first).getAge() > 80){
            death_breeder.push_back(it_q->first);
            //qDebug() <<"ID: " << it_q->first;
            ++it_q;
            continue;
        }//if

        //Case: White square
        if(std::get<0>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn())) == 0){

            //turn 90º clockwise
            this->breederAnts.at(it_q->first).turnAnt_clockwise();
            this->breederAnts.at(it_q->first).setShapeMx(this->breederAnts.at(it_q->first).getDirection());

            std::tuple<unsigned int, unsigned int> nextPos = this->breederAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->breederAnts.at(it_q->first).getDirection());



            if(!isOccupied(this->breederAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->breederAnts.at(it_q->first).getDirection()))){

                //qDebug() << this->breederAnts.at(it_q->first).getID() << ": [1] - " << "dir: " << this->breederAnts.at(it_q->first).getDirection();

                //flip the color of the square
                std::get<0>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn())) = true;
                std::get<1>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn()))
                        = -1;

                if(this->trace){
                    paintAntTrace(this->breederAnts.at(it_q->first).getRow(), this->breederAnts.at(it_q->first).getColumn(), this->breederAnts.at(it_q->first).getBackgroundColor());
                }else{
                    paintAntTrace(this->breederAnts.at(it_q->first).getRow(), this->breederAnts.at(it_q->first).getColumn(), qRgb(255,255,255));
                }//if-else

                //move forward one unit
                this->breederAnts.at(it_q->first).moveAnt(sizeMx);

            }else{

                std::random_device new_dir;
                unsigned int _newDir = new_dir()%4;
                std::tuple<unsigned int, unsigned int> newPos = this->breederAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir);

                //Colision: Nacimiento

                //Identificamos el tipo hormiga
                if(IdentifyAnt(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))) == "BREEDER"
                        && this->breederAnts.at(it_q->first).isInFront_BREEDERS(this->breederAnts.at(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))))){

                    qDebug() << "BREEDER BIRTH";
                    CreateAnt(this->breederAnts.at(it_q->first), this->breederAnts.at(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))));
                    birthsCount++;
                }//if



                if(!isOccupied(newPos)){

                    //qDebug() << this->breederAnts.at(it_q->first).getID() << ": [2]"  << "dir: " << this->breederAnts.at(it_q->first).getDirection();
                    this->breederAnts.at(it_q->first).setDirection(_newDir);
                    this->breederAnts.at(it_q->first).setShapeMx(this->breederAnts.at(it_q->first).getDirection());

                    //flip the color of the square
                    std::get<0>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn())) = true;
                    std::get<1>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn()))
                            = -1;
                    if(this->trace){
                        paintAntTrace(this->breederAnts.at(it_q->first).getRow(), this->breederAnts.at(it_q->first).getColumn(), this->breederAnts.at(it_q->first).getBackgroundColor());
                    }else{
                        paintAntTrace(this->breederAnts.at(it_q->first).getRow(), this->breederAnts.at(it_q->first).getColumn(), qRgb(255,255,255));
                    }//if-else

                    //move forward one unit
                    this->breederAnts.at(it_q->first).moveAnt(sizeMx);
                }else{
                    ++it_q;
                    continue;
                }//if-else


            }//if-else

        }else{//Case: Black square

            //turn 90º counter-clockwise
            this->breederAnts.at(it_q->first).turnAnt_cclockwise();
            this->breederAnts.at(it_q->first).setShapeMx(this->breederAnts.at(it_q->first).getDirection());

            std::tuple<unsigned int, unsigned int> nextPos = this->breederAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->breederAnts.at(it_q->first).getDirection());


            if(!isOccupied(this->breederAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->breederAnts.at(it_q->first).getDirection()))){

                //qDebug() << this->breederAnts.at(it_q->first).getID() << ": [3]"  << "dir: " << this->breederAnts.at(it_q->first).getDirection();

                //flip the color of the square
                std::get<0>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn())) = false;
                std::get<1>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn()))
                        = -1;
                paintAntTrace(this->breederAnts.at(it_q->first).getRow(), this->breederAnts.at(it_q->first).getColumn(), qRgb(255,255,255));

                //move forward one unit
                this->breederAnts.at(it_q->first).moveAnt(sizeMx);

            }else{

                std::random_device new_dir;
                unsigned int _newDir = new_dir()%4;
                //std::tuple<unsigned int, unsigned int> newPos = this->breederAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir);

                //Colision: Nacimiento

                //Identificamos el tipo hormiga
                if(IdentifyAnt(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))) == "BREEDER"
                        && this->breederAnts.at(it_q->first).isInFront_BREEDERS(this->breederAnts.at(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))))){

                    qDebug() << "BREEDER BIRTH";
                    CreateAnt(this->breederAnts.at(it_q->first), this->breederAnts.at(std::get<1>(this->mainMx.at(std::get<0>(nextPos)).at(std::get<1>(nextPos)))));

                }//if

                if(!isOccupied(this->breederAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir))){

                    //qDebug() << this->breederAnts.at(it_q->first).getID() << ": [4]" << "dir: " << this->breederAnts.at(it_q->first).getDirection();

                    this->breederAnts.at(it_q->first).setDirection(_newDir);
                    this->breederAnts.at(it_q->first).setShapeMx(this->breederAnts.at(it_q->first).getDirection());

                    //flip the color of the square
                    std::get<0>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn())) = true;
                    std::get<1>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn()))
                            = -1;
                    paintAntTrace(this->breederAnts.at(it_q->first).getRow(), this->breederAnts.at(it_q->first).getColumn(), qRgb(255,255,255));

                    //move forward one unit
                    this->breederAnts.at(it_q->first).moveAnt(sizeMx);
                }else{
                    ++it_q;
                    continue;
                }//if-else


            }//if-else

        }//if-else

        std::get<1>(this->mainMx.at(this->breederAnts.at(it_q->first).getRow()).at(this->breederAnts.at(it_q->first).getColumn()))
                = this->breederAnts.at(it_q->first).getID();

        paintAntShape(this->breederAnts.at(it_q->first).getRow(), this->breederAnts.at(it_q->first).getColumn(), this->breederAnts.at(it_q->first).getShapeMx()
                      , this->breederAnts.at(it_q->first).getAntColor(), this->breederAnts.at(it_q->first).getBackgroundColor());

        ++it_q;

    }//while

    //Killing Breeders
    this->deathsCounter_general += death_breeder.size();

    for(unsigned int i = 0; i < death_breeder.size(); i++){
       //qDebug() << i << ": " << death_breeder.at(i);
        std::get<1>(this->mainMx.at(this->breederAnts.at(death_breeder.at(i)).getRow()).at(this->breederAnts.at(death_breeder.at(i)).getColumn())) = -1;
        paintAntTrace(this->breederAnts.at(death_breeder.at(i)).getRow(), this->breederAnts.at(death_breeder.at(i)).getColumn(), qRgb(255,255,255));
        this->breederAnts.erase(death_breeder.at(i));
    }//for
    //death_breeder.clear();

    std::tuple<unsigned int, unsigned int> e;
    e = std::make_tuple(this->generation, this->birthsCount);
    this->Births.push_back(e);

}

void AntHill::Soldier_Management(unsigned int sizeMx){
    std::map<unsigned, Soldier_Ant>::iterator it_q = this->soldierAnts.begin();
    std::vector<unsigned int> death_soldier;

    while(it_q != this->soldierAnts.end()){
        //qDebug() << "ROW: "<< this->soldierAnts.at(i).getRow();
        //Debug() << "COLUMN: "<< this->soldierAnts.at(i).getColumn();

        //Death or Survive by Aage <= 80
        this->soldierAnts.at(it_q->first).increaseAge();
        if(this->soldierAnts.at(it_q->first).getAge() > 80){
            death_soldier.push_back(it_q->first);
            //qDebug() <<"ID: " << it_q->first;
            ++it_q;
            continue;
        }//if

        //Case: White square
        if(std::get<0>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn())) == 0){

            //turn 90º clockwise
            this->soldierAnts.at(it_q->first).turnAnt_clockwise();
            this->soldierAnts.at(it_q->first).setShapeMx(this->soldierAnts.at(it_q->first).getDirection());


            if(!isOccupied(this->soldierAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->soldierAnts.at(it_q->first).getDirection()))){

                //qDebug() << this->soldierAnts.at(it_q->first).getID() << ": [1] - " << "dir: " << this->soldierAnts.at(it_q->first).getDirection();

                //flip the color of the square
                std::get<0>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn())) = true;
                std::get<1>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn()))
                        = -1;
                if(this->trace){
                    paintAntTrace(this->soldierAnts.at(it_q->first).getRow(), this->soldierAnts.at(it_q->first).getColumn(), this->soldierAnts.at(it_q->first).getBackgroundColor());
                }else{
                    paintAntTrace(this->soldierAnts.at(it_q->first).getRow(), this->soldierAnts.at(it_q->first).getColumn(), qRgb(255,255,255));
                }//if-else

                //move forward one unit
                this->soldierAnts.at(it_q->first).moveAnt(sizeMx);

            }else{

                std::random_device new_dir;
                unsigned int _newDir = new_dir()%4;
                std::tuple<unsigned int, unsigned int> newPos = this->soldierAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir);

                if(!isOccupied(newPos)){

                    //qDebug() << this->soldierAnts.at(it_q->first).getID() << ": [2]"  << "dir: " << this->soldierAnts.at(it_q->first).getDirection();
                    this->soldierAnts.at(it_q->first).setDirection(_newDir);
                    this->soldierAnts.at(it_q->first).setShapeMx(this->soldierAnts.at(it_q->first).getDirection());

                    //flip the color of the square
                    std::get<0>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn())) = true;
                    std::get<1>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn()))
                            = -1;
                    if(this->trace){
                        paintAntTrace(this->soldierAnts.at(it_q->first).getRow(), this->soldierAnts.at(it_q->first).getColumn(), this->soldierAnts.at(it_q->first).getBackgroundColor());
                    }else{
                        paintAntTrace(this->soldierAnts.at(it_q->first).getRow(), this->soldierAnts.at(it_q->first).getColumn(), qRgb(255,255,255));
                    }//if-else

                    //move forward one unit
                    this->soldierAnts.at(it_q->first).moveAnt(sizeMx);
                }else{
                    ++it_q;
                    continue;
                }//if-else


            }//if-else

        }else{//Case: Black square

            //turn 90º counter-clockwise
            this->soldierAnts.at(it_q->first).turnAnt_cclockwise();
            this->soldierAnts.at(it_q->first).setShapeMx(this->soldierAnts.at(it_q->first).getDirection());

            if(!isOccupied(this->soldierAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->soldierAnts.at(it_q->first).getDirection()))){

                //qDebug() << this->soldierAnts.at(it_q->first).getID() << ": [3]"  << "dir: " << this->soldierAnts.at(it_q->first).getDirection();

                //flip the color of the square
                std::get<0>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn())) = false;
                std::get<1>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn()))
                        = -1;
                paintAntTrace(this->soldierAnts.at(it_q->first).getRow(), this->soldierAnts.at(it_q->first).getColumn(), qRgb(255,255,255));

                //move forward one unit
                this->soldierAnts.at(it_q->first).moveAnt(sizeMx);

            }else{

                std::random_device new_dir;
                unsigned int _newDir = new_dir()%4;

                if(!isOccupied(this->soldierAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir))){

                    //qDebug() << this->soldierAnts.at(it_q->first).getID() << ": [4]" << "dir: " << this->soldierAnts.at(it_q->first).getDirection();

                    this->soldierAnts.at(it_q->first).setDirection(_newDir);
                    this->soldierAnts.at(it_q->first).setShapeMx(this->soldierAnts.at(it_q->first).getDirection());

                    //flip the color of the square
                    std::get<0>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn())) = true;
                    std::get<1>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn()))
                            = -1;
                    paintAntTrace(this->soldierAnts.at(it_q->first).getRow(), this->soldierAnts.at(it_q->first).getColumn(), qRgb(255,255,255));

                    //move forward one unit
                    this->soldierAnts.at(it_q->first).moveAnt(sizeMx);
                }else{
                    ++it_q;
                    continue;
                }//if-else


            }//if-else

        }//if-else

        std::get<1>(this->mainMx.at(this->soldierAnts.at(it_q->first).getRow()).at(this->soldierAnts.at(it_q->first).getColumn()))
                = this->soldierAnts.at(it_q->first).getID();

        paintAntShape(this->soldierAnts.at(it_q->first).getRow(), this->soldierAnts.at(it_q->first).getColumn(), this->soldierAnts.at(it_q->first).getShapeMx()
                      , this->soldierAnts.at(it_q->first).getAntColor(), this->soldierAnts.at(it_q->first).getBackgroundColor());

        ++it_q;

    }//while

    //Killing Soldiers
    this->deathsCounter_general += death_soldier.size();
    for(unsigned int i = 0; i < death_soldier.size(); i++){
        //qDebug() << i << ": " << death_soldier.at(i);
        std::get<1>(this->mainMx.at(this->soldierAnts.at(death_soldier.at(i)).getRow()).at(this->soldierAnts.at(death_soldier.at(i)).getColumn())) = -1;
        paintAntTrace(this->soldierAnts.at(death_soldier.at(i)).getRow(), this->soldierAnts.at(death_soldier.at(i)).getColumn(), qRgb(255,255,255));
        this->soldierAnts.erase(death_soldier.at(i));
    }//for
    death_soldier.clear();
}

void AntHill::Worker_Management(unsigned int sizeMx){
    std::map<unsigned, Worker_Ant>::iterator it_q = this->workerAnts.begin();
    std::vector<unsigned int> death_worker;

    while(it_q != this->workerAnts.end()){
        //qDebug() << "ROW: "<< this->workerAnts.at(i).getRow();
        //Debug() << "COLUMN: "<< this->workerAnts.at(i).getColumn();

        //Death or Survive by Aage <= 80
        this->workerAnts.at(it_q->first).increaseAge();
        if(this->workerAnts.at(it_q->first).getAge() > 80){
            death_worker.push_back(it_q->first);
            //qDebug() <<"ID: " << it_q->first;
            ++it_q;
            continue;
        }//if

        //Case: White square
        if(std::get<0>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn())) == 0){

            //turn 90º clockwise
            this->workerAnts.at(it_q->first).turnAnt_clockwise();
            this->workerAnts.at(it_q->first).setShapeMx(this->workerAnts.at(it_q->first).getDirection());


            if(!isOccupied(this->workerAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->workerAnts.at(it_q->first).getDirection()))){

                //qDebug() << this->workerAnts.at(it_q->first).getID() << ": [1] - " << "dir: " << this->workerAnts.at(it_q->first).getDirection();

                //flip the color of the square
                std::get<0>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn())) = true;
                std::get<1>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn()))
                        = -1;
                if(this->trace){
                    paintAntTrace(this->workerAnts.at(it_q->first).getRow(), this->workerAnts.at(it_q->first).getColumn(), this->workerAnts.at(it_q->first).getBackgroundColor());
                }else{
                    paintAntTrace(this->workerAnts.at(it_q->first).getRow(), this->workerAnts.at(it_q->first).getColumn(), qRgb(255,255,255));
                }//if-else

                //move forward one unit
                this->workerAnts.at(it_q->first).moveAnt(sizeMx);

            }else{

                std::random_device new_dir;
                unsigned int _newDir = new_dir()%4;
                std::tuple<unsigned int, unsigned int> newPos = this->workerAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir);

                if(!isOccupied(newPos)){

                    //qDebug() << this->workerAnts.at(it_q->first).getID() << ": [2]"  << "dir: " << this->workerAnts.at(it_q->first).getDirection();
                    this->workerAnts.at(it_q->first).setDirection(_newDir);
                    this->workerAnts.at(it_q->first).setShapeMx(this->workerAnts.at(it_q->first).getDirection());

                    //flip the color of the square
                    std::get<0>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn())) = true;
                    std::get<1>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn()))
                            = -1;
                    if(this->trace){
                        paintAntTrace(this->workerAnts.at(it_q->first).getRow(), this->workerAnts.at(it_q->first).getColumn(), this->workerAnts.at(it_q->first).getBackgroundColor());
                    }else{
                        paintAntTrace(this->workerAnts.at(it_q->first).getRow(), this->workerAnts.at(it_q->first).getColumn(), qRgb(255,255,255));
                    }//if-else

                    //move forward one unit
                    this->workerAnts.at(it_q->first).moveAnt(sizeMx);
                }else{
                    ++it_q;
                    continue;
                }//if-else


            }//if-else

        }else{//Case: Black square

            //turn 90º counter-clockwise
            this->workerAnts.at(it_q->first).turnAnt_cclockwise();
            this->workerAnts.at(it_q->first).setShapeMx(this->workerAnts.at(it_q->first).getDirection());

            if(!isOccupied(this->workerAnts.at(it_q->first).simulateMoveAnt(sizeMx,this->workerAnts.at(it_q->first).getDirection()))){

                //qDebug() << this->workerAnts.at(it_q->first).getID() << ": [3]"  << "dir: " << this->workerAnts.at(it_q->first).getDirection();

                //flip the color of the square
                std::get<0>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn())) = false;
                std::get<1>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn()))
                        = -1;
                paintAntTrace(this->workerAnts.at(it_q->first).getRow(), this->workerAnts.at(it_q->first).getColumn(), qRgb(255,255,255));

                //move forward one unit
                this->workerAnts.at(it_q->first).moveAnt(sizeMx);

            }else{

                std::random_device new_dir;
                unsigned int _newDir = new_dir()%4;

                if(!isOccupied(this->workerAnts.at(it_q->first).simulateMoveAnt(sizeMx,_newDir))){

                    //qDebug() << this->workerAnts.at(it_q->first).getID() << ": [4]" << "dir: " << this->workerAnts.at(it_q->first).getDirection();

                    this->workerAnts.at(it_q->first).setDirection(_newDir);
                    this->workerAnts.at(it_q->first).setShapeMx(this->workerAnts.at(it_q->first).getDirection());

                    //flip the color of the square
                    std::get<0>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn())) = true;
                    std::get<1>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn()))
                            = -1;
                    paintAntTrace(this->workerAnts.at(it_q->first).getRow(), this->workerAnts.at(it_q->first).getColumn(), qRgb(255,255,255));

                    //move forward one unit
                    this->workerAnts.at(it_q->first).moveAnt(sizeMx);
                }else{
                    ++it_q;
                    continue;
                }//if-else


            }//if-else

        }//if-else

        std::get<1>(this->mainMx.at(this->workerAnts.at(it_q->first).getRow()).at(this->workerAnts.at(it_q->first).getColumn()))
                = this->workerAnts.at(it_q->first).getID();

        paintAntShape(this->workerAnts.at(it_q->first).getRow(), this->workerAnts.at(it_q->first).getColumn(), this->workerAnts.at(it_q->first).getShapeMx()
                      , this->workerAnts.at(it_q->first).getAntColor(), this->workerAnts.at(it_q->first).getBackgroundColor());

        ++it_q;

    }//while

    //Killing Workers
    this->deathsCounter_general += death_worker.size();
    for(unsigned int i = 0; i < death_worker.size(); i++){
        //qDebug() << i << ": " << death_worker.at(i);
        std::get<1>(this->mainMx.at(this->workerAnts.at(death_worker.at(i)).getRow()).at(this->workerAnts.at(death_worker.at(i)).getColumn())) = -1;
        paintAntTrace(this->workerAnts.at(death_worker.at(i)).getRow(), this->workerAnts.at(death_worker.at(i)).getColumn(), qRgb(255,255,255));
        this->workerAnts.erase(death_worker.at(i));
    }//for
    death_worker.clear();


}


void AntHill::advance(int phase){
    //qDebug() << Q_FUNC_INFO;

    if(!phase) return;
    unsigned int sizeMx = this->sizeAntHill;

//    qDebug() << "G:" << this->generation;
//    for (const std::vector<std::tuple<bool, int>> &s : this->mainMx) {
//        for (std::tuple<bool, int> m : s) {
//           std::cout << std::get<1>(m) << " ";
//        }
//        std::cout<<std::endl;
//    }

    //Queen
    if(!this->queenAnts.empty()){
        Queen_Management(sizeMx);
    }//if

    //Breeder
    if(!this->breederAnts.empty()){
        Breeder_Management(sizeMx);
    }//if

    //Soldier
    if(!this->soldierAnts.empty()){
        Soldier_Management(sizeMx);
    }//if

    //Worker
    if(!this->workerAnts.empty()){
        Worker_Management(sizeMx);
    }//if

    std::tuple<unsigned int, unsigned int> e;
    e = std::make_tuple(this->generation, this->deathsCounter_general);

    std::tuple<unsigned int, unsigned int> e2;
    e2 = std::make_tuple(this->generation, this->aliveAnts);
    this->DensityInfo.push_back(e2);
    this->Deaths.push_back(e);

    this->generation++;
    this->update();
}


