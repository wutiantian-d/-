#include "registerDialog.h"
#include "ui_registerDialog.h"
#include<LoginDialog.h>
registerDialog::registerDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::registerDialog)
{
    ui->setupUi(this);
}
registerDialog::~registerDialog()
{
    delete ui;
}

void registerDialog::on_pushButton_clicked()
{
   QString name= ui->lineEdit_name->text();
   QString pass=ui->lineEdit_pass->text();
   if(name.isEmpty()||pass.isEmpty())
   {
       QMessageBox::warning(this,"警告","用户名或者密码错误");
       return;
   }
   DbManager * pd= DbManager::getInstance();
   UserData user;
   user.name=name;
   user.pass=pass;
   bool ok=pd->insertUser(user);
   if(ok)
   {
       QMessageBox::information(this,"","register success");
        emit sendinfo(name, pass);
       this->close();
   }
   else
   {
       QMessageBox::information(this,"","register failed");
   }
}
