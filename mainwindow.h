#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
// Qt6 播放器核心类
#include <QMediaPlayer>
#include <QAudioOutput>

// 歌曲列表、路径相关
#include <QList>
#include <QUrl>
#include <QFileInfo>

// 列表显示数据模型
#include <QStandardItemModel>

// 定时器（更新进度条）
#include <QTimer>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    QMediaPlayer *player;

    QString drtTime; //歌曲时长
    QString pstTime; //播放时长


private slots:
    // ========== 按钮点击槽函数 ==========
    void on_open_clicked();        // 打开歌曲
    void on_PLayer_clicked();      // 播放
    void on_Pause_clicked();       // 暂停
    void on_stop_clicked();        // 停止
    void on_prev_clicked();        // 上一首
    void on_next_clicked();        // 下一首
    void on_volumm_clicked();      // 静音/取消静音

    // ========== 功能自动执行函数 ==========
    void updateProgress();         // 更新播放进度条
    void onMediaEnd();             // 一首歌播放完毕

    // ========== 滑动条 & 列表 ==========
    void on_silider_volumm_valueChanged(int value); // 音量条变化
    void onListClicked(const QModelIndex &index);   // 点击列表切歌

private:

    // 播放器核心
    QMediaPlayer *m_player;        // 播放器
    QAudioOutput *m_audioOutput;   // 音频输出（控制音量、静音）

    // 播放列表
    QList<QUrl> m_playlist;        // 歌曲路径列表
    int m_currentIndex;            // 当前播放第几首

    // 列表显示模型
    QStandardItemModel *m_model;

    // ========== 工具函数 ==========
    QString getSongName(const QString &path);  // 从路径提取歌曲名（无后缀）
    void playByIndex(int index);               // 根据索引播放歌曲
};
#endif // MAINWINDOW_H
