#include "MainWindow.h"
#include"LoginDialog.h"
#include"registerDialog.h"
#include <QApplication>

int main(int argc, char *argv[])
{

    QApplication a(argc, argv);

    LoginDialog l;
    registerDialog r;
    l.show();
    return a.exec();
}
