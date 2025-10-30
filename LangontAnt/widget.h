#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QDebug>
#include "anthill.h"
#include <QGraphicsScene>
#include <QTimer>
#include <QMessageBox>
#include <QFileDialog>
#include <QOpenGLWidget>
#include <QPixmap>
#include <QChart>
#include <QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QLegend>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QLineSeries>
#include <QtCharts/QSplineSeries>

QT_BEGIN_NAMESPACE
namespace Ui { class Widget; }
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void StartAntHill();
    void StopAntHill();
    void PauseAntHill();
    void applyZoom();
    void setSizeAntHill();
    void updateLabels();
    void saveAnthill();
    void loadAnthill();
    void displayCharts();

private:
    Ui::Widget *ui;
    AntHill *myItem;
    QGraphicsScene *myscene; //Se debe inicializar en el constructor
    QTimer *timer;
    QChart *chart_Density;
    QChart *chart_log10;
    QChart *chart_Births;
    QChart *chart_Deaths;
    bool isPause = false;
    bool enableAntTrace = false;
};
#endif // WIDGET_H
