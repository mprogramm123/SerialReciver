#include <QObject>
#include <QSerialPort>
#include <QDebug>
#include <QString>


class DataGetter : public QObject{
    Q_OBJECT
    
    public:
    DataGetter(QObject* parent = nullptr)
        : QObject(parent) , serie(new QSerialPort(this)) {}

    public slots:
    //وقتی ترد استارت خورد این تابع صدا زده میشه
    void getData(){
        serie->setPortName("COM5");
        serie->setBaudRate(QSerialPort::Baud9600);
        serie->open(QIODevice::ReadOnly);
        connect(serie,&QSerialPort::readyRead,this,[this](){
            QByteArray data;
            data += serie->readAll();
            if(!data.contains("\r")){
               qDebug() << data;
               emit sendData(data);
            }
       }); 
     }
     
     signals:
     void sendData(QString data);

     private:
     QSerialPort* serie;
};
#include "datagetter.moc"


