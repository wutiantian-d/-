#include "AudioRecorder.h"
AudioRecorder::AudioRecorder(QObject *parent) : QObject(parent)
{
    recorder=new QAudioRecorder(this);
    //绑定录音状态信号（用于触发录音完成信号）
    connect(recorder,&QAudioRecorder::stateChanged,this,&AudioRecorder::onStateChange);

    // 配置录音格式（PCM编码的WAV格式，兼容性强）
        QAudioEncoderSettings audioSettings;
        audioSettings.setCodec("audio/pcm");       // 编码格式
        audioSettings.setSampleRate(44100);        // 采样率（标准音质）
        audioSettings.setBitRate(128000);          // 比特率
        audioSettings.setChannelCount(2);          // 双声道
        audioSettings.setQuality(QMultimedia::HighQuality); // 音质等级
        recorder->setAudioSettings(audioSettings);
}
  //开始录音（参数：当前歌曲名-》唯一录音文件名
void AudioRecorder::startRecord(const QString &musicName)
{
    if(recorder->state()==QAudioRecorder::RecordingState)
    {
        qDebug()<<"已经在录音中，无需重复启动";
        return;
    }
    QDir recordDir("D:/music/record");
    if(!recordDir.exists())
    {
        recordDir.mkpath("D:/music/record");
    }
    //生成唯一录音文件名；D:/music/song/歌曲名_时间戳.wav
    QString timeStamp=QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss");
    recordPath=QString("D:/music/record/%1_%2.wav").arg(musicName).arg(timeStamp);
    //设置录音输出路径并启动录音
    recorder->setOutputLocation(QUrl::fromLocalFile(recordPath));
    recorder->record();
    qDebug()<<"录音开始 文件路径"<<recordPath;

}
//停止录音（返回录音文件路径）
QString AudioRecorder::stopRecord()
{
    if(recorder->state()==QAudioRecorder::RecordingState)
    {
        recorder->stop();
        qDebug()<<"录音停止，文件保存到"<<recordPath;
    }
    return  recordPath;
}
    //判断正在录音
bool AudioRecorder::isRecording() const
{
    return recorder->state()==QAudioRecorder::RecordingState;
}
//获取当前录音路径
QString AudioRecorder::getRecord() const
{
     return recordPath;
}
  //录音状态变化触发（内部使用）
void AudioRecorder::onStateChange(QMediaRecorder::State state)
{
    if(state==QMediaRecorder::StoppedState && !recordPath.isEmpty())
    {
        emit recordFinished(recordPath);
    }
}
