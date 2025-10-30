#include "widget.h"
#include "./ui_widget.h"

Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget), myscene(new QGraphicsScene(this)), timer(new QTimer(this)), myItem(new AntHill())
{
    ui->setupUi(this);
    this->myscene->addItem(myItem);
    ui->graphicsView->setScene(this->myscene);
    ui->graphicsView->setRenderHint(QPainter::Antialiasing);

    //For new versions
    ui->tab_2->setDisabled(true);

    //Zoom and Rotation
    connect(ui->horizontalSlider_Zoom,&QSlider::valueChanged,this,[=](){
        ui->label_ZoomValue->setText(QString::number(ui->horizontalSlider_Zoom->value()) +  "%");
    });
    connect(ui->horizontalSlider_Rotation,&QSlider::valueChanged,this,[=](){
        ui->label_RotationValue->setText(QString::number(ui->horizontalSlider_Rotation->value()) +  "º");
    });
    connect(ui->horizontalSlider_Zoom, &QSlider::valueChanged, this, &Widget::applyZoom);
    connect(ui->horizontalSlider_Rotation, &QSlider::valueChanged, this, &Widget::applyZoom);

    //Play
    connect(ui->pushButton_Play, &QPushButton::clicked, this, &Widget::StartAntHill);
    ui->pushButton_Play->setDisabled(true);

    //Random and File set Anthill
    ui->pushButton_SetRandom->setDisabled(true);
    connect(ui->pushButton_SetRandom, &QPushButton::clicked, this, [=](){
        ui->pushButton_Play->setDisabled(false);
        this->myItem->buildAnthillRandomly(this->myItem->getSizeAntHill());
        this->myItem->setMx(this->myItem->getSizeAntHill());

    });
    connect(ui->pushButton_SetAnthill, &QPushButton::clicked, this, [=](){
        ui->pushButton_Play->setDisabled(false);
        //building
        this->myItem->setMx(this->myItem->getSizeAntHill());
    });

    //Stop
    connect(ui->pushButton_Stop, &QPushButton::clicked, this, &Widget::StopAntHill);
    connect(ui->pushButton_Pause, &QPushButton::clicked, this, &Widget::PauseAntHill);
    ui->pushButton_Pause->setDisabled(true);
    ui->pushButton_Stop->setDisabled(true);

    //Size
    connect(ui->pushButton_SetSize, &QPushButton::clicked, this, &Widget::setSizeAntHill);

    //Trace

    connect(ui->checkBox_AntTrace, &QCheckBox::stateChanged, this, [=](){
        if(this->enableAntTrace){
            this->enableAntTrace = false;
        }else{
            this->enableAntTrace = true;
        }//if-else
        this->myItem->enableTrace(this->enableAntTrace);
    });

    //File
    ui->pushButton_SetAnthill->setDisabled(true);
    connect(ui->toolButton_SaveFile, &QToolButton::clicked, this, &Widget::saveAnthill);
    connect(ui->toolButton_LoadFile, &QToolButton::clicked, this, &Widget::loadAnthill);

    //Charts
    ui->pushButton_DisplayCharts->setDisabled(true);
    connect(ui->pushButton_DisplayCharts, &QPushButton::clicked, this, &Widget::displayCharts);

    //Timer
    connect(this->timer, &QTimer::timeout, myscene, &QGraphicsScene::advance);
    connect(this->timer, &QTimer::timeout, this, &Widget::updateLabels);


}

Widget::~Widget(){
    delete ui;
}

void Widget::StartAntHill(){
    qDebug() << Q_FUNC_INFO;
    this->timer->start(350);
    ui->pushButton_Play->setDisabled(true);
    ui->pushButton_Stop->setDisabled(false);
    ui->pushButton_Pause->setDisabled(false);
}

void Widget::StopAntHill(){
    qDebug() << Q_FUNC_INFO;
    this->timer->stop();
    this->myItem->restartGeneration();
    ui->pushButton_Stop->setDisabled(true);
    ui->pushButton_Play->setDisabled(false);
    ui->pushButton_Pause->setDisabled(true);
    ui->pushButton_DisplayCharts->setDisabled(false);
}

void Widget::PauseAntHill(){
    qDebug() << Q_FUNC_INFO;
    qDebug("HOLA MUNDO");
    if(!this->isPause){
        this->isPause = true;
        this->timer->stop();
        ui->pushButton_Pause->setText("Unpause");
    }else{
        this->isPause = false;
        this->timer->start(350);
        ui->pushButton_Pause->setText("Pause");
    }//if-else
}

void Widget::applyZoom(){
    //qDebug() << Q_FUNC_INFO;
    qreal scale = qPow(qreal(2), (ui->horizontalSlider_Zoom->value() - 250) / qreal(50));
    QTransform matrix;
    matrix.scale(scale, scale);
    matrix.rotate(ui->horizontalSlider_Rotation->value());
    ui->graphicsView->setTransform(matrix);
    ui->graphicsView->update();
}

void Widget::setSizeAntHill(){
    qDebug() << Q_FUNC_INFO;
    ui->pushButton_SetRandom->setDisabled(false);
    ui->pushButton_SetSize->setDisabled(true);
    ui->spinBox_Size->setDisabled(true);
    ui->toolButton_LoadFile->setDisabled(true);
    ui->pushButton_SetAnthill->setDisabled(true);

    this->myItem->setSizeAntHill(ui->spinBox_Size->value());

    QString msg;
    msg = "The size of antHill was established: " + QString::number(ui->spinBox_Size->value());

    QMessageBox::information(this, "Info Message", msg);

}

void Widget::updateLabels(){
    ui->label_Generation->setText(QString::number(this->myItem->getGeneration()));
    ui->label_aliveAnts->setText(QString::number(this->myItem->getAliveAnts()));
}

void Widget::saveAnthill(){
    qDebug(Q_FUNC_INFO);

    QMessageBox msgBox;
    QString fileName = QFileDialog::getSaveFileName(this,
        tr("Save File"), "/Users/mard/Desktop/Game_Of_Life/Langton_Archivo_txt", tr("Text files (*.txt)"));

    if(fileName.isEmpty()){
        QString msg = "Archivo no especificado";
        QMessageBox::warning(this, "Info Message", msg);
        return;
    }
    if(this->myItem->saveFile(fileName.toStdString())){
        msgBox.setText("File succesfully saved");
        msgBox.exec();
    }else{
        msgBox.setText("ERROR");
        msgBox.exec();
    }//if

}

void Widget::loadAnthill(){
    qDebug(Q_FUNC_INFO);


    QString fileName = QFileDialog::getOpenFileName(this,
        tr("Open File"), "/Users/mard/Desktop/Game_Of_Life/Archivos_txt", tr("Text files (*.txt)"));

    if(fileName.isEmpty()){
       QString msg = "Archivo no especificado";
       QMessageBox::warning(this, "Info Message", msg);
        return;
    }

    //housekeeping
    ui->pushButton_SetAnthill->setDisabled(false);
    ui->pushButton_SetSize->setDisabled(true);
    ui->pushButton_SetRandom->setDisabled(true);
    ui->toolButton_LoadFile->setDisabled(true);

    qDebug() << "\t |-> " <<fileName;
    if(!this->myItem->loadFile(fileName)){
        //Mandar mensaje en pantalla de error
        qDebug() << "ERROR";
        QMessageBox::warning(this, "Info Message", "ERROR");
        return;
    }
    QMessageBox::information(this, "Info Message", "Loaded File");


}

void Widget::displayCharts(){
    qDebug(Q_FUNC_INFO);
    if(this->myItem->DensityInfo.empty() && this->myItem->Births.empty() && this->myItem->Deaths.empty()){
        qDebug() << "ERROR";
        QMessageBox::warning(this, "Info Message", "ERROR: lists are empty");
        return;
    }//if

    int tam_Density = this->myItem->DensityInfo.size();
    int tam_Births = this->myItem->Births.size();
    int tam_Deaths = this->myItem->Deaths.size();

    //Creating series
    QLineSeries *seriesDensity = new QLineSeries();
    seriesDensity->setPointsVisible(true);

    QLineSeries *seriesLog = new QLineSeries();
    seriesLog->setPointsVisible(true);

    QLineSeries *seriesBirths = new QLineSeries();
    seriesBirths->setPointsVisible(true);

    QLineSeries *seriesDeaths = new QLineSeries();
    seriesDeaths->setPointsVisible(true);


    //Adding data: Density and Log
    for(int i =0; i< tam_Density; i++){
            float x = std::get<0>(this->myItem->DensityInfo.at(i));
            float y = std::get<1>(this->myItem->DensityInfo.at(i));
            //series->append(x,y);
            //qDebug() <<"Normal: " <<QPointF(x,y);
            //qDebug() <<"Log10:  " <<QPointF(x,std::log10(y));
            *seriesDensity << QPointF(x,y);
            *seriesLog << QPointF(x,std::log10(y));
    }//for

    for(int i =0; i< tam_Births; i++){
            float x = std::get<0>(this->myItem->Births.at(i));
            float y = std::get<1>(this->myItem->Births.at(i));
            //series->append(x,y);
            //qDebug() <<"Normal: " <<QPointF(x,y);
            *seriesBirths << QPointF(x,y);
    }//for

    for(int i =0; i< tam_Deaths; i++){
            float x = std::get<0>(this->myItem->Deaths.at(i));
            float y = std::get<1>(this->myItem->Deaths.at(i));
            //series->append(x,y);
            //qDebug() <<"Normal: " <<QPointF(x,y);
            *seriesDeaths << QPointF(x,y);
    }//for


    this->chart_Density = new QChart();
    this->chart_log10 = new QChart();
    this->chart_Births = new QChart();
    this->chart_Deaths = new QChart();

    this->chart_Density->legend()->hide();
    this->chart_log10->legend()->hide();
    this->chart_Births->legend()->hide();
    this->chart_Deaths->legend()->hide();

    this->chart_Density->addSeries(seriesDensity);
    this->chart_log10->addSeries(seriesLog);
    this->chart_Births->addSeries(seriesBirths);
    this->chart_Deaths->addSeries(seriesDeaths);



    //Themes
    chart_Density->setTheme(QChart::ChartThemeDark);
    chart_log10->setTheme(QChart::ChartThemeDark);
    chart_Births->setTheme(QChart::ChartThemeDark);
    chart_Deaths->setTheme(QChart::ChartThemeDark);


    //Axes
    chart_Density->createDefaultAxes();
    chart_log10->createDefaultAxes();
    chart_Births->createDefaultAxes();
    chart_Deaths->createDefaultAxes();


    chart_Density->setTitle("Density");
    chart_log10->setTitle("Log 10 - Density");
    chart_Births->setTitle("Births");
    chart_Deaths->setTitle("Deaths");


    QChartView *chartView = new QChartView(chart_Density);
    chartView->setRenderHint(QPainter::Antialiasing);

    QChartView *chartView2 = new QChartView(chart_log10);
    chartView2->setRenderHint(QPainter::Antialiasing);

    QChartView *chartView3 = new QChartView(chart_Births);
    chartView3->setRenderHint(QPainter::Antialiasing);

    QChartView *chartView4 = new QChartView(chart_Deaths);
    chartView4->setRenderHint(QPainter::Antialiasing);



    ui->dockWidget_Density->setWidget(chartView);
    ui->dockWidget_LogDensity->setWidget(chartView2);
    ui->dockWidget_Births->setWidget(chartView3);
    ui->dockWidget_Deaths->setWidget(chartView4);

//   /* QImage mi;
//    QPainter painter(&mi);
//    painter.setRenderHint(QPainter::Antialiasing);
//    chartView->render(&painter);
//    mi.save("/Users/mard/Desktop/img.jpg",0,-1);*/

//   /* QImage img(800, 600, QImage::Format_ARGB32);
//    QPainter painter;
//    painter.begin(&img);
//    chartView->render(&painter);
//    painter.setRenderHint(QPainter::Antialiasing);
//    painter.end();
//    img.save("/Users/mard/Desktop/img.png",0,-1);*/

////    QPixmap p = chartView->grab();
////    p.save("/Users/mard/Desktop/img.png", "PNG");

//    QPixmap p(chartView->size().expandedTo(QSize(100,100)));

//    p = chartView->grab(QRect(QPoint(0,0), chartView->size())).scaled(chartView->size());
//    p.save("/Users/mard/Desktop/img.png", "PNG");

//        QPixmap p(ui->dockWidget_Density->maximumSize());

//        p = chartView->grab(QRect(QPoint(0,0), ui->dockWidget_Density->maximumSize())).scaled(ui->dockWidget_Density->maximumSize());
//        p.save("/Users/mard/Desktop/img.png", "PNG");

}
