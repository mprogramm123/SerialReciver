#include <QString>
#include <QApplication>
#include <QWidget>
#include <QThread>
#include "datagetter.cpp"
#include <QLabel>
#include <QGridLayout>
#include <QtCharts/QLineSeries>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QSqlDatabase>
#include <QSqlError>
#include <QDebug>
#include <QSqlQuery>

int main(int argc,char* argv[]){
    QApplication app(argc,argv);
    QWidget window;

    //ساخت و اضافه کردن دیتابیس
    QSqlDatabase base = QSqlDatabase::addDatabase("QSQLITE");
    base.setDatabaseName("Position.db");
    if(!base.open()){
       qDebug() << base.lastError();
    }
    QSqlQuery create(base);
    create.exec("CREATE TABLE IF NOT EXISTS position("
        "id INTEGER PRIMARY KEY AUTOINCREMENT ,"
        "x INTEGER ,"
        "y INTEGER "
        ")");
    
    //ساخت نمودار و رسم آن
    QLineSeries* serie = new QLineSeries(&window);
    serie->append(0,0);
    QChart* chart = new QChart();
    chart->addSeries(serie);
    chart->createDefaultAxes();
    QChartView* view = new QChartView(chart);
    view->setRenderHint(QPainter::Antialiasing);
    view->setFixedSize(400, 300);

    //لیبل وسط برنامه
    QVBoxLayout vertical(&window);
    QLabel label(&window);
    label.setText("show data");
    label.setStyleSheet(
        "color : #000000;"
        "font-size : 25px;"
        "margin-left: 150px;"
    );

    vertical.addWidget(&label);
    vertical.addWidget(view);
    vertical.setSpacing(20);
    vertical.addStretch(1);
    vertical.setContentsMargins(450,200,0,0);
    
    //ساخت شی و ترد
    QThread* thread = new QThread();
    DataGetter* worker = new DataGetter();
    worker->moveToThread(thread);

    QObject::connect(thread,&QThread::started,worker,&DataGetter::getData);

    //پاکسازی به صورت امن
    QObject::connect(thread,QThread::finished,thread,QObject::deleteLater);
    QObject::connect(thread,QThread::finished,worker,QObject::deleteLater);

    //وقتی دیتا اومد به ترد اصلی ارسال بشه
    QObject::connect(worker,&DataGetter::sendData,&window,[&](int x,int y){
        qDebug() << "x: " << x << "y: " << y;
        int* maxY = new int();
        int* maxX = new int();
        *maxX = 10;
        *maxY = 10;
        if(x > *maxX){
            *maxX = x;
        }
        if(y > *maxY){
            *maxY = y; 
        }
        serie->append(x,y);
        chart->axes(Qt::Horizontal).first()->setRange(0, *maxX);
        chart->axes(Qt::Vertical).first()->setRange(0, *maxY);
    });
    thread->start();
    
    window.setLayout(&vertical);
    window.show();
    return app.exec();
}

