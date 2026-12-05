#include "widget.h"
#include "ui_widget.h"
#include <QDialog>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QStringList>
#include <algorithm>
#include <QMessageBox>
#include <fstream>
#include <QTableWidget>
#include <QDoubleValidator>
#include <QIntValidator>
//fix database 
void Widget::on_table_cellChanged(int row,int column)
{
    if (!ui->table->item(row ,2))return;
    
    QSqlQuery query(db);
    //set SQL COMMAND
    query.prepare("Update INV SET name =:name,price =:price ,count = :count WHERE id =:id");
    query.bindValue(":id",ui->table->item(row,0)->data(Qt::UserRole).toInt());
    query.bindValue(":name",ui->table->item(row,0)->text());
    query.bindValue(":price",ui->table->item(row,1)->text().toDouble());
    query.bindValue(":count",ui->table->item(row,2)->text().toInt());

    if (!query.exec()) QMessageBox::critical(this,"Error","PLEASE ENTER A VALID INPUT");
}
//se
void Widget::add_table_values(QVector<QLineEdit *> inputs)
{
    ui->table->blockSignals(true);
    auto *item=new QTableWidgetItem(inputs[0]->text());
    item->setData(Qt::UserRole,id);
    ui->table->insertRow(row);
    ui->table->setItem(row,0,item);
    ui->table->setItem(row,1,new QTableWidgetItem(inputs[1]->text()));
    ui->table->setItem(row,2,new QTableWidgetItem(inputs[2]->text()));
    ui->table->blockSignals(false);
    row++;id++;
}
//
void Widget::initial_table()
{
    ui->table->blockSignals(true);
    ui->table->setRowCount(0);
    //set variables
    QSqlQuery query(db);
    query.exec("SELECT *  FROM INV");
    while (query.next())
    {

        //fix
        int Id = query.value("id").toInt();
        if(Id >= id) id = Id+ 1;
        auto * item = new QTableWidgetItem(query.value("name").toString());
        //
        item->setData(Qt::UserRole,Id);
        //add values
        ui->table->insertRow(row);
         ui->table->setItem(row,0,item);
         ui->table->setItem(row,1,new QTableWidgetItem(query.value("price").toString()));
         ui->table->setItem(row,2,new QTableWidgetItem(query.value("count").toString()));
        row++;
    }
    ui->table->blockSignals(false);
    
}
Widget::Widget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::Widget)
{
    
    ui->setupUi(this);
    //set data base
    db = QSqlDatabase::addDatabase("QSQLITE");
    const char* dataBaseName = "items.db";
    db.setDatabaseName(dataBaseName);
    //fix data base not error
    if (!db.open())
    {
        std::ofstream file(dataBaseName);
        file<<"";
    } ;
    QSqlQuery query(db);
    //
    query.exec(
        "CREATE TABLE IF NOT EXISTS INV("
        "id INT PRIMARY KEY,"
        "name char(100) NOT NULL,"
        "price Decimal(10,2),"
        "count INT);"
    );
    initial_table();

    ui->table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

}

Widget::~Widget()
{
    delete ui;
}

void Widget::on_add_item_clicked()
{

    //set message box variable
    QDialog *msg = new QDialog(this);
    //
    msg->setWindowTitle("Add Item");
    
    QFormLayout *layout = new QFormLayout(msg);

    //set data added
    data.clear();
    data<<"Name:"<<"Price:"<<"Count:";
    QVector<QLineEdit*> inputs;
    for (auto i = std::begin(QList<QString>(data)); i != std::end(QList<QString>(data)); i++) 
    {
        //add input
        auto input =new QLineEdit(msg);
        layout->addRow(*i,input);
        inputs.append(input);
    }
    inputs[1]->setValidator(new QDoubleValidator(0.0,9999999999.99,2,this));
    inputs[2]->setValidator(new QIntValidator(this));
    //set button ok
    QPushButton * ok = new QPushButton(msg);
    ok->setText("Ok");
    connect(ok,&QPushButton::clicked,msg,&QDialog::accept);
    layout->addRow(ok);
    //show that
    if (msg->exec()==QDialog::Accepted)
    {
        bool is_ok = true;
        for (auto i = inputs.begin(); i !=inputs.end(); i++)
        {
            if ((*i)->text() == "")
            {
                //set error function
                QMessageBox::critical(this,"Error","InvalidInput Enter All Values");
                is_ok = false;
                break;
                
            }
        }
        //add dataBase
        if(is_ok)
        {
            QSqlQuery query(db);
            //add item
            query.prepare("INSERT INTO INV (id,Name,Price,Count) VALUES (:id,:Name,:Price,:Count);");
            query.bindValue(":id",id);
            query.bindValue(":Name",inputs[0]->text());
            query.bindValue(":Price",inputs[1]->text().toDouble());
            query.bindValue(":Count",inputs[2]->text().toInt());
            //
            if (!query.exec())  QMessageBox::critical(this,"Type Error","Invalide Input You Need To Enter Real Type");
            else add_table_values(inputs);
            
        }
    }
    else
    {
    }
    delete msg;
}