#ifndef REGISTERDIALOG_H
#define REGISTERDIALOG_H
#include"LoginDialog.h"
#include <QDialog>
#include<QDebug>
#include<QMessageBox>
#include "DbManager.h"


namespace Ui {
class registerDialog;
}

class registerDialog : public QDialog
{
    Q_OBJECT

public:
    explicit registerDialog(QWidget *parent = nullptr);
    ~registerDialog();
signals:
    void sendinfo(QString name,QString pass);
private slots:
    void on_pushButton_clicked();

private:
    Ui::registerDialog *ui;

};

#endif // REGISTERDIALOG_H
