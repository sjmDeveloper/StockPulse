#pragma once

#include <QWidget>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlDatabase>
#include <QVector>
#include <QLineEdit>
QT_BEGIN_NAMESPACE
namespace Ui {
    class Widget;
}
QT_END_NAMESPACE

class Widget : public QWidget
{
    Q_OBJECT

public:
    explicit Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    Ui::Widget *ui;
    QStringList data;
    QSqlDatabase db;
    int id = 1; 
    int row=0 ;
private slots:
    void on_add_item_clicked();
    void initial_table();
    void add_table_values(QVector<QLineEdit*> inputs);
    void on_table_cellChanged(int row,int column);
};
