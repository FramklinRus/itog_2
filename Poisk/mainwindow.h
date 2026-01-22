#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QTableWidget>
#include "bd.h"
#define DB_path "./bd.ini"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_lineEdit_textEdited(const QString &arg1);
    void DB_connect(bool status);
    void allResults(QList <QString> word, QList <int> freq, QList <QString> name);
    void requestResult(QMap<QString, int> all);
    void on_pushButton_search_clicked();
    void on_pushButton_clear_clicked();
private:
    Ui::MainWindow *ui;
    BD *database;

    QString sql = QString(
                      "SELECT d.id, d.name, d.path, w.word, wd.frequency "
                      "FROM documents d "
                      "JOIN word_documents wd ON d.id = wd.document_id "
                      "JOIN words w ON w.id = wd.word_id "
                      "WHERE w.word IN (%1);"
        );
    QString sql2 = QString(
        "SELECT d.id, d.name, d.path, w.word, wd.frequency "
        "FROM documents d "
        "JOIN word_documents wd ON d.id = wd.document_id "
        "JOIN words w ON w.id = wd.word_id "
        "ORDER BY w.word, d.name;"
        );
    QString por;

};
#endif // MAINWINDOW_H
