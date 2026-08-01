#include "DbManager.h"
DbManager* DbManager::instance=nullptr;
DbManager::DbManager()
{

    db=QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("user.db");
    db.open();
    createTable();

}
DbManager::DbManager(const DbManager &o)
{

}
DbManager *DbManager::getInstance()
{
    if(instance==nullptr)
    {
        instance=new DbManager();
    }
    return  instance;
}

void DbManager::createTable()
{
    QString sql="create table if not exists user_info "
                "(id  integer primary key autoincrement,"
                "name varchar(20),"
                "pass varchar(20));";
    QSqlQuery query;
    bool ok =query.exec(sql);
    if(ok)
    {
        qDebug()<<"user create success";
    }
    else
    {
        qDebug()<<"user create failed";
    }
    sql="create table if not exists history_info"
        "(userName varchar(20),"
        "musicName varchar(50));";
    ok=query.exec(sql);
    if(ok)
    {
        qDebug()<<"history create success";
    }
    else
    {
        qDebug()<<"history create failed";
    }
    // 创建录音历史记录表
    sql ="create table if not exists history_record"
         "(userName varchar(20),"
         "musicName varchar(50),"
         "record_path varchar(100),"
         "create_time DATETIME DEFAULT CURRENT_TIMESTAMP)";
       ok = query.exec(sql);
       if (ok) {
           qDebug()<<"record history create success";
       } else {
           qDebug()<<"record history create failed";
    }
}
void DbManager::release()
{
    if(instance != nullptr)
    {
        delete instance;
        instance =nullptr;
    }
}

bool DbManager::insertUser(UserData &user)
{
    QString sql="SELECT count(*) FROM user_info where name=?;";
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(0,user.name);
    query.exec();
    int count=-1;
    if(query.next())
    {
        count=query.value(0).toInt();
        if(count>0)
        {
            qDebug()<<count<<" "<<"user is exists";
            return false;
        }
        sql="INSERT INTO user_info (name,pass) VALUES(?,?);";
        query.prepare(sql);
        query.bindValue(0,user.name);
        query.bindValue(1,user.pass);
        bool ok=query.exec();
        if(ok)
        {
            qDebug()<<"user insert success";
            return true;
        }
        else
        {
            qDebug()<<"user insert failed";
            return  false;
        }

    }
    return  false;
}

bool DbManager::selectUser(UserData &user)
{
    QString sql="SELECT count(*) FROM user_info WHERE name=? AND pass=?;";
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(0,user.name);
    query.bindValue(1,user.pass);
    query.exec();
    int count=-1;
    if(query.next())
    {
        count=query.value(0).toInt();
        if(count>0)
        {
            qDebug()<<count<<" "<<"user is exists ,login success";
            return true;
        }
        else
        {
            qDebug()<<count<<" "<<"user is not exists ,login failed";
            return  false;
        }
    }
    return  false;

}

bool DbManager::insertHistoryInfo(QString username, QString filename)
{
    QString sql="INSERT INTO history_info VALUES(?,?);";
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(0,username);
    query.bindValue(1,filename);
    bool ok=query.exec();
    if(ok)
    {
        qDebug()<<"history insert success";
        return true;
    }
    else
    {
        qDebug()<<"history insert failed";
        return  false;
    }


}

void DbManager::selectHistoryInfo(QString username, set<QString> &infos)
{
    QString sql="SELECT musicName FROM history_info WHERE userName = ?;";
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(0,username);
    query.exec();
    while(query.next())
    {
       QString filename= query.value(0).toString();
       infos.insert(filename);
    }
    qDebug()<<"history count"<<infos.size();
}

bool DbManager::insertRecordHistory(QString &username, QString &musicName, QString recordPath)
{
    QString sql="INSERT INTO history_record(userName,musicName,record_path) VALUES (?,?,?);";
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(0,username);
    query.bindValue(1,musicName);
    query.bindValue(2,recordPath);
    bool ok=query.exec();
    if(ok)
    {
        qDebug()<<"record history insert success";
        return true;
    }
    else
    {
        qDebug()<<"record history insert failed";
        return  false;
    }
}

void DbManager::selectRecordHistory(QString &username, QList<QStringList> &recordList)
{
    QString sql="SELECT * FROM history_record WHERE username = ?;";
    QSqlQuery query;
    query.prepare(sql);
    query.bindValue(0,username);
    bool ok=query.exec();
    if(ok)
    {
        qDebug()<<"record history select success";
        if (query.exec())
        {
               while (query.next()) {
                   QStringList record;
                   record << query.value(0).toString()  // 歌曲名
                          << query.value(1).toString()  // 录音路径
                          << query.value(2).toString(); // 时间
                   recordList.append(record);
               }
          }
    }
    else
    {
        qDebug()<<"record history select failed";

    }
}
