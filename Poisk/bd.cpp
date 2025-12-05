#include "bd.h"

BD::BD(QObject *parent)
    : QObject{parent}
{


    dataBase = QSqlDatabase::addDatabase("QPSQL", "searcher");




}





void BD::ConnectToDataBase(const QString &path)
{

    QSettings settings(path, QSettings::IniFormat);
    settings.beginGroup("DB");
    qDebug() << "all" << settings.childGroups();

    DbConfig cfg;
    cfg.host = settings.value("host").toString();
    cfg.port = settings.value("port").toInt();
    cfg.name = settings.value("database").toString();
    cfg.user = settings.value("user").toString();
    cfg.password = settings.value("password").toString();

    settings.endGroup();


    dataBase.setHostName(cfg.host);
    dataBase.setPort(cfg.port);
    dataBase.setDatabaseName(cfg.name);
    dataBase.setUserName(cfg.user);
    dataBase.setPassword(cfg.password);




        emit sig_succes(dataBase.open());
}

void BD::Select(const QString &request)
{

    Data d;
    read = new QSqlQuery(dataBase);
    QMap<QString, int> all;

    read->exec(request);
    if(!read->next()) {
        QMessageBox::information(nullptr, "Поиск", "Ничего не найдено");
    }
    else{
    do
    {
        d.id=read->value(0).toInt();
        d.freq=read->value(4).toInt();
        d.name=read->value(1).toString();
        d.word=read->value(3).toString();

        all[d.name]+=d.freq;

    } while (read->next());
    qDebug()<<"stop";
    }

    emit sig_requestResult(all);

}

void BD::Select2(const QString &request)
{
    Data d;
    read = new QSqlQuery(dataBase);
     read->exec(request);
     QMap<QString, int> all;
     QList <QString> name_file;
     QList <QString> word;
     QList <int> freq;
     int count=0;
     qDebug()<< read->size();
     if(!read->next()) {
         QMessageBox::information(nullptr, "Поиск", "Ничего не найдено");
     }
     else{
         do
         {
             d.id=read->value(0).toInt();
             d.freq=read->value(4).toInt();
             d.name=read->value(1).toString();
             d.word=read->value(3).toString();

             all[d.word]+=d.freq;
             name_file.append(d.name);
             word.append(d.word);
             freq.append(d.freq);
             count++;

         } while (read->next());

emit sig_allResult(word, freq, name_file);

}

}





