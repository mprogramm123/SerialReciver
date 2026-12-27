#include <QObject>
#include <QSerialPort>
#include <QDebug>
#include <QString>
#include <QStringList>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>

class DataGetter : public QObject{
    Q_OBJECT
    
    public:
    DataGetter(QObject* parent = nullptr)
        : QObject(parent) , serie(new QSerialPort(this)) {
            database = QSqlDatabase::addDatabase("QSQLITE","Worker");
                  database.setDatabaseName("Position.db");
                  if(!database.open()){
                     qDebug() << database.lastError();
                  }
        }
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

                  //اضافه کردن دیتا به دیتابیس
                  QSqlQuery insert(database);
                  database.transaction();
                  insert.prepare("INSERT INTO position(x,y) VALUES(:x,:y)");
                  insert.bindValue(":x",x);
                  insert.bindValue(":y",y);
                  
                  if(!insert.exec()){
                    database.rollback();
                    qDebug() << database.lastError();
                    return;
                  }
                  database.commit();
               }
            }
       }); 
     }
     
     signals:
     void sendData(int x,int y);

     private:
     QSerialPort* serie;
     QSqlDatabase database;
};
#include "datagetter.moc"


