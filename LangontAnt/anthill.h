#ifndef ANTHILL_H
#define ANTHILL_H

#include <QGraphicsItem>
#include <vector>
#include <map>
#include <string>
#include <iostream>
#include <tuple>
#include <random>
#include <QPixmap>
#include <QImage>
#include <QDebug>
#include <QPainter>
#include <QGraphicsScene>
#include <QIODevice>
#include <QFile>
#include <QStringList>
#include <fstream>
#include "queen_ant.h"
#include "breeder_ant.h"
#include "soldier_ant.h"
#include "worker_ant.h"

class AntHill : public QGraphicsItem{

private:
    //Tamaño del hormiguero
    unsigned int sizeAntHill = 5;

    //Matriz principal (comportamiento global)
    std::vector<std::vector<std::tuple<bool, int>>> mainMx;

    //Matriz temporal (intercambio)
    std::vector<std::vector<std::tuple<bool, int>>> tempMx;

    //Elementos de la población (4 tipos/ reinas - reproductoras - soldado - trabajadoras)
    //          ID        Tipo hormiga
    std::map<unsigned int, Queen_Ant> queenAnts; //reinas
    std::map<unsigned int, Breeder_Ant> breederAnts; //reproductoras
    std::map<unsigned int, Soldier_Ant> soldierAnts; //soldados
    std::map<unsigned int, Worker_Ant> workerAnts; // trabajadoras


    //Visualizacion grafica del hormiguero
    QImage imgMx;

    //Contador de ID de hormigas
    unsigned int counterID = 0;

    //Contador de hormigas vivas por generación
    unsigned int aliveAnts;

    //Generación
    unsigned int generation;

    QRgb green_color = qRgb(0, 255, 0); // negro(1);

    QRgb white_color = qRgb(255, 255, 255); // blanco(0)

    bool trace;

public:
    //Contador de muertes general
    unsigned long deathsCounter_general;

    //Contador de nacimientos
     unsigned long birthsCount;

    // < generacion, hormigas vivas>
    std::vector<std::tuple<unsigned int, unsigned int>> DensityInfo;

    // < generacion, hormigas muertas>
    std::vector<std::tuple<unsigned int, unsigned int>> Deaths;

    // < generacion, nacimientos>
    std::vector<std::tuple<unsigned int, unsigned int>> Births;

    //Constructor
    AntHill();

    //Construye el hormiguero de manera aleatoria
    void buildAnthillRandomly(unsigned int _sizeAntHill);

    //Regresa el tamaño del hormiguero
    unsigned int getSizeAntHill();

    //Establece el tamaño del hormiguero
    void setSizeAntHill(unsigned int _sizeAntHill);

    //Establece la matriz principal con valores aleatorios
    void setMx(unsigned int _sizeAntHill);

    //Regresa una copia de la matriz
    std::vector<std::vector<std::tuple<bool, int>>> getMx();

    //Regresa el numero de hormigas vivas
    unsigned int getAliveAnts();

    //Regresa el numero de generaciones
    unsigned int getGeneration();

    //Restablece el numero de generaciones a cero
    void restartGeneration();

    //Habilita el rastro de las hormigas
    void enableTrace(bool _opc);

    /* --- OVERRIDE FUNCTIONS: QGrphicsItem ---*/

    //Regresa un rectangulo con dimensiones predefinidas por el programador
    QRectF boundingRect() const override;

    // *Da forma al objeto (CONFIRMAR DEFINICION MEDIANTE PRUEBAS)
    //QPainterPath shape() const override;

    //Se encarga de dibujar la figura en el sistema de coordenadas local (CONFIRMAR MEDIANTE PRUEBAS)
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *item, QWidget *widget) override;

    //Coloca la forma de la hormiga en la imagen
    void paintAntShape(unsigned int _row, unsigned int _column, std::vector<std::vector<unsigned int>> _shapeMx , QRgb _antColor, QRgb _backgroundColor);

    //Pinta el cuadro que se ocupo por una hormiga
    void paintAntTrace(unsigned int _row, unsigned int _column, QRgb _backgroundColor);

    //Verifica que no este ocuapdo la celda
    bool isOccupied(std::tuple<unsigned int, unsigned int> _tempMoveAnt);

    //Guarda la configuración del hormiguero
    bool saveFile(std::string  _fileName);

    //Carga la configuración al hormiguero
    bool loadFile(QString _fileName);

protected:

    /* --- FUNCIONES PARA CONTROL DE COLISIONES --- */

    //Mantiene positivo el valor
    unsigned int positive(unsigned int n);

    //Identifica el tipo de hormiga
    std::string IdentifyAnt(unsigned int AntID);

    //Agrega una nuevo elemento al hormiguero
    void CreateAnt(Breeder_Ant _father, Breeder_Ant _Mother);

    //Administra la interacción entre las hromigas tipo: QUEEN
    void Queen_Management(unsigned int sizeMx);

    //Administra la interacción entre las hromigas tipo: BREEDER
    void Breeder_Management(unsigned int sizeMx);

    //Administra la interacción entre las hromigas tipo: SOLDIER
    void Soldier_Management(unsigned int sizeMx);

    //Administra la interacción entre las hromigas tipo: WORKER
    void Worker_Management(unsigned int sizeMx);



protected slots:
    void advance(int phase) override;
};

#endif // ANTHILL_H
