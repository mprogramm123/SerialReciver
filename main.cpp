#include <QString>
#include <QApplication>
#include <QWidget>
#include <QThread>
#include "datagetter.cpp"
#include <QLabel>
#include <QGridLayout>

int main(int argc,char* argv[]){
    QApplication app(argc,argv);
    QWidget window;

    //لیبل وسط برنامه
    QGridLayout grid(&window);
    QLabel label(&window);
    label.setText("the primary text");
    label.setStyleSheet(
        "color : #000000;"
        "font-size : 25px;"
    );
    grid.addWidget(&label,0,0,Qt::AlignCenter);
    
    //ساخت شی و ترد
    QThread* thread = new QThread();
    DataGetter* worker = new DataGetter();
    worker->moveToThread(thread);

    QObject::connect(thread,&QThread::started,worker,&DataGetter::getData);

    //وقتی دیتا اومد به ترد اصلی ارسال بشه
    QObject::connect(worker,&DataGetter::sendData,&window,[&](QString data){
        label.setText(data);
        label.setStyleSheet(
        "color : #d93600;"
        "font-size : 25px;"
    );
    });
    thread->start();
    
    window.setLayout(&grid);
    window.show();
    return app.exec();
}

