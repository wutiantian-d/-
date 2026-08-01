#include "LoginDialog.h"
#include "ui_LoginDialog.h"
#include"registerDialog.h"
#include"MainWindow.h"
LoginDialog::LoginDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::LoginDialog)
{
    ui->setupUi(this);
}

LoginDialog::~LoginDialog()
{
    delete ui;
}

void LoginDialog::on_pushButton_login_clicked()
{
   QString name= ui->lineEdit_name->text();
    QString  pass= ui->lineEdit_pass->text();
    if(name.isEmpty()||pass.isEmpty())
    {
        QMessageBox::information(this,"","user or password not NULL");
        return ;
    }
    UserData user;
    user.name=name;
    user.pass=pass;
   bool ok= DbManager::getInstance()->selectUser(user);
   if(ok)
   {
       MainWindow *mw=new MainWindow(name);
       mw->show();
       this->close();
   }
   else
   {
       qDebug()<<"user login failed";
       QMessageBox::information(this,"","login falied");
       return ;
   }

}

void LoginDialog::on_pushButton_register_clicked()
{
    registerDialog *pr=new registerDialog(this);
    connect(pr,&registerDialog::sendinfo,  this,&LoginDialog:: slot_recvInfo);
    pr->show();
}

void LoginDialog:: slot_recvInfo(QString name, QString pass)
{
    ui->lineEdit_name->setText(name);
    ui->lineEdit_pass->setText(pass);

}

