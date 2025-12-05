#ifndef BD_H
#define BD_H

#include <QObject>
#include <QSettings>
#include <QSqlDatabase>
#include <QSqlError>
#include <QSqlQuery>
#include <QDateTime>
#include<QMessageBox>
struct DbConfig {
    QString host;
    int port;
    QString name;
    QString user;
    QString password;
};

struct Data
{
    int id;
    QString name;
    QString path;
    QString word;
    int freq;

};

class BD : public QObject
{
    Q_OBJECT
public:
    explicit BD(QObject *parent = nullptr);
   void ConnectToDataBase(const QString &path);
    void Select(const QString &request);
   void Select2(const QString &request);
signals:
    void sig_succes(bool status);
    void sig_result(QString result);
    void sig_allResult(QList <QString> word, QList <int> freq, QList <QString> name);
    void sig_requestResult(QMap<QString, int> all);
private:
    QSqlDatabase dataBase;
    QSqlQuery* read =nullptr;
    QSqlQuery* doc =nullptr;
    QSqlQuery* wordBD =nullptr;
    QSqlQuery* doc_word =nullptr;

};

#endif // BD_H
