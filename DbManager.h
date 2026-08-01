#ifndef DBMANAGER_H
#define DBMANAGER_H
#include<QSqlDatabase>
#include<QSqlQuery>
#include<QDebug>
#include<set>

using namespace std;
struct UserData
{
    int id;
    QString name;
    QString pass;
};
class DbManager
{
    DbManager();
    DbManager(const DbManager& o);
    static DbManager *instance;
       void createTable();
       QSqlDatabase db;
public:
    static DbManager *getInstance();
      static void release();
      bool insertUser(UserData& user);
      bool selectUser(UserData& user);
      //向历史记录表里插入记录
      bool insertHistoryInfo(QString username,QString filename);
      void selectHistoryInfo(QString username,set<QString>& infos);
      //录音历史记录
      bool insertRecordHistory(QString &username,QString &musicName,QString recordPath);
      void selectRecordHistory(QString &username,QList<QStringList> &recordList);
};

#endif // DBMANAGER_H
