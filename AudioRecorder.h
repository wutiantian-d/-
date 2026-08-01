#ifndef AUDIORECORDER_H
#define AUDIORECORDER_H
#include<QObject>//信号与槽
#include<QAudioRecorder>//录音
#include<QUrl>//路径
#include<QDateTime>//时间戳
#include<QDir>//目录操作类
#include<QMediaRecorder>//媒体录制基类，提供录音功能
#include<QFileDialog>
class AudioRecorder:public QObject
{
    Q_OBJECT
public:
    explicit AudioRecorder(QObject *parent=nullptr);
    //开始录音（参数：当前歌曲名-》唯一录音文件名）
    void startRecord(const QString &musicName);
    //停止录音（返回录音文件路径）
    QString stopRecord();
    //判断正在录音
   bool isRecording() const;
    //获取当前录音路径
    QString getRecord() const;

signals:
    //录音完成信号
    void recordFinished(QString &recordPath);
private slots:
    //录音状态变化触发（内部使用）
    void onStateChange(QMediaRecorder::State state);
private:
    QAudioRecorder *recorder;
    QString recordPath;
};

#endif // AUDIORECORDER_H
