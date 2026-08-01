#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include<QListWidgetItem>
#include<QListWidget>
#include <QMainWindow>
#include<QDebug>
#include<QDir>
#include<QFileDialog>
#include<QMediaPlayer>
#include<QMediaPlaylist>
#include<QMessageBox>
#include<DbManager.h>
#include"LoginDialog.h"
#include "AudioRecorder.h"
#include<set>//保存历史记录歌名
using namespace std;
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QString name, QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_pushButton_chonse_dir_clicked();

    void on_pushButton_change_user_clicked();

    void on_pushButton_pre_clicked();

    void on_pushButton_play_clicked();

    void on_pushButton_next_clicked();

    void on_comboBox_currentIndexChanged(int index);
    //槽函数，接收到当前的进度
    void slot_positionchanged(qint64 position);

    void on_horizontalSlider_sliderMoved(int position);

    void on_listWidget_itemDoubleClicked(QListWidgetItem *item);

    void on_horizontalSlider_volume_sliderMoved(int position);
    //录音
    void on_pushButton_record_clicked();
    void slot_recordFinshed(QString &recordPath);

private:
    Ui::MainWindow *ui;
    QMediaPlayer *player;
    QMediaPlaylist *list;
     QStringList musicnames;
     set<QString> historyMusic;
     QString userName;
     //录音
     AudioRecorder *audioRecorder;
     QMediaPlayer *recordPlayer;
     QString currentMusicPath;
};
#endif // MAINWINDOW_H
