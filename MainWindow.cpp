#include "MainWindow.h"
#include "ui_MainWindow.h"
#include"DbManager.h"

MainWindow::MainWindow(QString name, QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    player=new QMediaPlayer(this);
    list=new QMediaPlaylist(this);
    list->setPlaybackMode(QMediaPlaylist::Loop);
    connect(player,&QMediaPlayer::positionChanged,this,&MainWindow::slot_positionchanged);
    //给播放器设置默认的音量
    player->setVolume(50);
    ui->horizontalSlider_volume->setValue(50);
    ui->label_user->setText("当前用户："+name);
    userName=name;
    DbManager::getInstance()->selectHistoryInfo(userName,historyMusic);
    for(auto it=historyMusic.begin();it!=historyMusic.end();it++)
    {
        ui->listWidget_history->addItem(*it);
    }
    //录音
    audioRecorder=new AudioRecorder(this);//录音
    recordPlayer=new QMediaPlayer(this);//音频
    connect(audioRecorder,&AudioRecorder::recordFinished,this,&MainWindow::slot_recordFinshed);

}

MainWindow::~MainWindow()
{
    delete ui;
}

//选择歌单 提取到目录下所有的.mp3结尾的文件 显示到listwiget列表中）
void MainWindow::on_pushButton_chonse_dir_clicked()
{
    QString path=QFileDialog::getExistingDirectory(this,"选择歌曲目录","D:/music");
    qDebug()<<path;
    if(!path.isEmpty())
    {
        QDir dir(path,"*.mp3");
        if(dir.exists())
        {
            musicnames=dir.entryList(QDir::Files,QDir::Name);
            ui->listWidget->addItems(musicnames);
            for(auto name:musicnames)
            {
                QString s1=path+"/"+name;
                qDebug()<<s1;
                list->addMedia(QUrl(path+"/"+name));
            }
            player->setPlaylist(list);
            list->setCurrentIndex(0);
            ui->label_music_name->setText(musicnames[0]);
        }
    }
}

void MainWindow::on_pushButton_change_user_clicked()
{
    LoginDialog *pl=new LoginDialog();
    pl->show();
    player->stop();
    ui->listWidget_history->clear();
    this->close();

}

void MainWindow::on_pushButton_pre_clicked()
{
    list->previous();
    player->play();
}

void MainWindow::on_pushButton_play_clicked()
{
    if(list->mediaCount() == 0)//没有配置多媒体源
    {
        QMessageBox::information(this,"","没有配置多媒体");
        return;
    }
    QMediaPlayer::State cur = player->state();
    if (cur == QMediaPlayer::PlayingState)
    {
        player->pause();
        ui->pushButton_play->setIcon(QIcon(":/cc2.webp"));
    }
    else
    {
        player->play();
        ui->pushButton_play->setIcon(QIcon(":/xx.png"));
    }
    //       于 QMediaPlayer::State 枚举类型的三个可能值之一，另外两个是：
    //       QMediaPlayer::PausedState：暂停状态（调用 pause() 后）
    //       QMediaPlayer::StoppedState：停止状态（初始状态或调用 stop() 后）
}

void MainWindow::on_pushButton_next_clicked()
{
    list->next();
    player->play();
}

void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    switch (index)
    {
    case 0:
        list->setPlaybackMode(QMediaPlaylist::Loop);
        break;
    case 1:
        list->setPlaybackMode(QMediaPlaylist::Random);
        break;
    case 2:
        list->setPlaybackMode(QMediaPlaylist::CurrentItemInLoop);
        break;
    }
}
//播放进度
void MainWindow::slot_positionchanged(qint64 position)
{
    qDebug()<<position;
    //获取歌曲的长度
    qint64 musiclength= player->duration();
    //将当前的长度设置给进度条
    ui->horizontalSlider->setMaximum(musiclength);
    //将当前的播放位置也设置给进度条
    ui->horizontalSlider->setValue(position);
    //获取现在正在播放的歌曲
    int index=list->currentIndex();
    //去容器找到歌曲名字
    QString fileName= musicnames.at(index);
    //显示到label上
    ui->label_music_name->setText(fileName);

    //显示播放时长 实时时长position  总时长musiclength
    //[00:02 : 03:45]
    int len =musiclength/1000;//总的秒数
    int min =len/60;
    int sec=len%60;
    int cur_min=position/1000/60;
    int cur_sec=position/1000%60;
    //将实时时长和总时长组合到一起并显示
    QString str = QString("[%1 : %2   /  %3 : %4]")
            .arg(cur_min,2,10,QChar('0'))
            .arg(cur_sec,2,10,QChar('0'))
            .arg(min,2,10,QChar('0'))
            .arg(sec,2,10,QChar('0'));
    ui->label_time->setText(str);
    if(player->state()==QMediaPlayer::PlayingState)
        if(!historyMusic.count(musicnames[index]))
        {
            //当前的歌曲插入到set容器中
            historyMusic.insert(musicnames[index]);
            //向历史记录中也插入一条数据
            ui->listWidget_history->addItem(musicnames[index]);
            //数据库插入一条历史记录
            DbManager::getInstance()->insertHistoryInfo(userName,musicnames[index]);
        }
}

void MainWindow::on_horizontalSlider_sliderMoved(int position)
{
    //将当前进度条的位置设置给播放器
    player->setPosition(position);
}
//列表的双击信号槽函数，*item指针：双击的是哪一行 item就指向谁
void MainWindow::on_listWidget_itemDoubleClicked(QListWidgetItem *item)
{
    //根据item指针变成行号
    int index=ui->listWidget->row(item);
    //播放双击这首歌
    list->setCurrentIndex(index);

}

void MainWindow::on_horizontalSlider_volume_sliderMoved(int position)
{
    //给音乐播放器设置音量
    player->setVolume(position);
}

void MainWindow::on_pushButton_record_clicked()
{
    // 检查是否已选择歌曲
    if (musicnames.isEmpty()) {
        QMessageBox::information(this, "提示", "请先选择歌曲目录！");
        return;
    }
    int currentIndex = list->currentIndex();
    QString currentMusic = musicnames[currentIndex];

    if (audioRecorder->isRecording()) {
        // 停止录音
        audioRecorder->stopRecord();
        ui->pushButton_record->setText("开始跟读");
        ui->pushButton_record->setStyleSheet("background-color: #4CAF50; color: white;");
    } else {
        // 开始录音（自动播放歌曲）
        audioRecorder->startRecord(currentMusic);
        ui->pushButton_record->setText("停止跟读");
        ui->pushButton_record->setStyleSheet("background-color: #f44336; color: white;");

        if (player->state() != QMediaPlayer::PlayingState) {
            player->play();
        }
        QMessageBox::information(this,"","录音开始");
       // ui->textBrowser_currentLrc->append("\n【提示】录音已开始，请跟着歌词唱～");
    }
}

void MainWindow::slot_recordFinshed(QString &recordPath)
{
    if (list->currentIndex() >= 0 && list->currentIndex() < musicnames.size()) {
        bool saveSuccess = DbManager::getInstance()->insertRecordHistory(
                    userName,
                    musicnames[list->currentIndex()],
                recordPath
                );

        // 界面提示结果
        if (saveSuccess) {
            QMessageBox::information(
                this,                  // 父窗口（当前 MainWindow，确保弹窗在窗口上方）
                "录音完成",             // 弹窗标题
                QString("文件已保存至：\n%1").arg(recordPath),  // 弹窗内容（包含保存路径）
                QMessageBox::Ok        // 弹窗按钮（仅“确定”按钮）
            );
        } else {
            QMessageBox::information(this,"录音失败","录音失败，没有插入数据库中");
        }
    }
}
