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
    Data info;
    read = new QSqlQuery(dataBase);
    QMap<QString, int> all;
    if (!read->exec(request)) {
        qCritical() << "Ошибка выполнения запроса:" << read->lastError().text();
        QMessageBox::critical(nullptr, "Ошибка базы данных",
                              "Не удалось выполнить поиск:\n" + read->lastError().text());
        delete read;
        read = nullptr;
        return;
    }
    if(!read->next()) {
        QMessageBox::information(nullptr, "Поиск", "Ничего не найдено");

    }
    else{
    do
    {
        info.id=read->value(0).toInt();
        info.freq=read->value(4).toInt();
        info.name=read->value(1).toString();
        info.word=read->value(3).toString();

        all[info.name]+=info.freq;

    } while (read->next());
    qDebug()<<"stop";
    }
    emit sig_requestResult(all);
    delete read;
    read=nullptr;
}

void BD::Select2(const QString &request)
{
    Data info_2;
    read = new QSqlQuery(dataBase);
    if (!read->exec(request)) {
        qCritical() << "Ошибка выполнения запроса:" << read->lastError().text();
        QMessageBox::critical(nullptr, "Ошибка базы данных",
                              "Не удалось выполнить поиск:\n" + read->lastError().text());
        delete read;
        read = nullptr;
        return;
    }
     QMap<QString, int> all;
     QList <QString> name_file;
     QList <QString> word;
     QList <int> freq;
     int count=0;

     if(!read->next()) {
         QMessageBox::information(nullptr, "Поиск", "Ничего не найдено");
     }
     else{
         do
         {
             info_2.id=read->value(0).toInt();
             info_2.freq=read->value(4).toInt();
             info_2.name=read->value(1).toString();
             info_2.word=read->value(3).toString();

             all[info_2.word]+=info_2.freq;
             name_file.append(info_2.name);
             word.append(info_2.word);
             freq.append(info_2.freq);
             count++;

         } while (read->next());
emit sig_allResult(word, freq, name_file);
}
     delete read;
     read=nullptr;
}





