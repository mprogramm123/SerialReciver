#include <QString>
#include <QApplication>
#include <QWidget>
#include <QThread>
#include "datagetter.cpp"

int main(int argc,char* argv[]){
    QApplication app(argc,argv);
    QWidget window;
    
    //ساخت شی و ترد
    QThread* thread = new QThread();
    DataGetter* worker = new DataGetter();
    worker->moveToThread(thread);

    QObject::connect(thread,&QThread::started,worker,&DataGetter::getData);
    thread->start();
    
    window.show();
    return app.exec();
}

