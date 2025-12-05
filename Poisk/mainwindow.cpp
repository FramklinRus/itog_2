#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->pushButton->setText("Искать");
    ui->pushButton_2->setText("Очистить поле вывода");
    ui->pushButton->setEnabled(false);
    ui->horizontalLayout_2->addWidget(ui->pushButton);
    ui->horizontalLayout_2->addWidget(ui->pushButton_2);

    database=new BD();


    ui->label->setStyleSheet("background-color: red; border-radius: 10px;");
    connect(database, &BD::sig_succes,this, &MainWindow::DB_connect);
    database->ConnectToDataBase(DB_path);
    connect(database, &BD::sig_allResult,this, &MainWindow::allResults);
    database->Select2(sql2);
    ui->tabWidget->setTabText(0, "Результат поиска");
    ui->tabWidget->setTabText(1, "Все слова в БД");
 connect(database, &BD::sig_requestResult,this, &MainWindow::requestResult);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_lineEdit_textEdited(const QString &arg1)
{

    if (ui->lineEdit->text()=="")
    {
      ui->pushButton->setEnabled(false);
    }
    else
    {
      ui->pushButton->setEnabled(true);
    }
}


void MainWindow::on_pushButton_clicked()
{
    QString lol;


    lol=ui->lineEdit->text();
    QStringList list1=lol.split(" ");
  lol="'" + list1.join("','")+"'";
    por=sql.arg(lol);
  database->Select(por);



}


void MainWindow::on_pushButton_2_clicked()
{
    ui->listWidget->clear();
}

void MainWindow::DB_connect(bool status)
{
    if (!status)
    {
        ui->label->setStyleSheet("background-color: red; border-radius: 10px;");
        ui->label->setText("Ошибка в подключении к БД");
    }
    else
    {
       ui->label->setStyleSheet("background-color: green; border-radius: 10px;");
        ui->label->setText("БД подключена");
    }
}

void MainWindow::allResults(QList <QString> word, QList <int> freq, QList <QString> name)
{
    ui->tableWidget->setColumnCount(3);
    ui->tableWidget->setRowCount(word.size());
    QStringList text={"Слово", "Частота появления в тексте", "Название файла"};
    ui->tableWidget->setHorizontalHeaderLabels(text);
int count=0;

        for (auto i = word.cbegin(), end = word.cend(); i != end; ++i)
        {

            ui->tableWidget->setItem(count,0,new QTableWidgetItem(word[count]));
            ui->tableWidget->setItem(count,1,new QTableWidgetItem(QString::number(freq[count])));
              ui->tableWidget->setItem(count,2,new QTableWidgetItem(name[count]));
            count++;
        }




}

void MainWindow::requestResult(QMap<QString, int> all)
{
 ui->listWidget->addItem("Поиск : "+ui->lineEdit->text());

 QMapIterator<QString, int> i(all);

  QList<QPair<QString, int>> items;

 while (i.hasNext()) {
i.next();
     qDebug()<< qPrintable(i.key()) << ": " << i.value();
     items.append(qMakePair(i.key(), i.value()));


}
 for (int i = 0; i < items.size() - 1; ++i) {

     for (int j = 0; j < items.size() - i - 1; ++j) {


         if (items[j].second < items[j + 1].second) {
             qSwap(items[j], items[j + 1]);
         }
     }

 }
 QString text;
 if (items.size()<=10)
 {
 for (int i = 0; i < items.size(); ++i)
     {
         text="Файл: "+items[i].first+", Релеватность: "+ QString::number(items[i].second);
         ui->listWidget->addItem(text);
     }


 }

 else
 {
     for (int i = 0; i < 10; ++i)
     {
         text="Файл: "+items[i].first+", Релеватность: "+ QString::number(items[i].second);
         ui->listWidget->addItem(text);
     }
 }
}
