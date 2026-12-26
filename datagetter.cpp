#include <QObject>
#include <QSerialPort>
#include <QDebug>
#include <QString>
#include <QStringList>

class DataGetter : public QObject{
    Q_OBJECT
    
    public:
    DataGetter(QObject* parent = nullptr)
        : QObject(parent) , serie(new QSerialPort(this)) {}
    ~DataGetter(){
        if(serie->isOpen()){
           serie->close();
        }
    }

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
               QStringList position = QString::fromUtf8(data).split(',');
               if(!position.isEmpty()){
                  int x = position[0].toInt();
                  int y = position[1].toInt();
                  emit sendData(x,y);
               }
            }
       }); 
     }
     
     signals:
     void sendData(int x,int y);

     private:
     QSerialPort* serie;
};
#include "datagetter.moc"


