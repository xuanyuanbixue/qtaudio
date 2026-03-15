#include "mainwindow.h"
#include "ui_mainwindow.h"
// 文件选择对话框
#include <QFileDialog>
// 消息提示框
#include <QMessageBox>
// 文件路径工具
#include <QDir>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // ===================== 1. 初始化播放器 =====================
    m_player = new QMediaPlayer(this);              // 创建播放器
    m_audioOutput = new QAudioOutput(this);        // 创建音频输出
    m_player->setAudioOutput(m_audioOutput);       // 把音频输出绑定到播放器

    // ===================== 2. 初始化变量 =====================
    m_currentIndex = -1;                           // 默认未播放任何歌曲
    m_model = new QStandardItemModel(this);        // 创建列表数据模型
    ui->listView->setModel(m_model);               // 把模型设置给listView

    // ===================== 3. 音量默认值 =====================
    ui->silider_volumm->setValue(50);              // 音量条默认50
    m_audioOutput->setVolume(0.5);                 // 音量0.5（范围0~1）

    // ===================== 4. 播放器信号连接 =====================
    // 播放状态改变（这里暂时不用处理，留空）
    connect(m_player, &QMediaPlayer::playbackStateChanged, this, [=](){});

    // 监听媒体状态：播放完毕时自动切歌
    connect(m_player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status){
        if(status == QMediaPlayer::EndOfMedia)     // 如果播放到末尾
            onMediaEnd();                          // 自动下一首
    });

    // ===================== 5. 定时器：更新进度条 =====================
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &MainWindow::updateProgress);
    timer->start(500);                             // 每500ms刷新一次

    // ===================== 6. 点击列表切歌 =====================
    connect(ui->listView, &QListView::clicked, this, &MainWindow::onListClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}


// ===================== 工具函数：提取歌曲名 =====================
QString MainWindow::getSongName(const QString &path)
{
    QFileInfo info(path);       // 获取文件信息
    return info.baseName();     // 返回不带后缀的文件名（例如：晴天.mp3 → 晴天）
}

// ===================== 打开歌曲按钮 =====================
void MainWindow::on_open_clicked()
{
    // 弹出文件选择框，支持多选
    QStringList files = QFileDialog::getOpenFileNames(this,"选择音频",QDir::homePath(),"音频 (*.mp3 *.wav *.flac *.m4a)");

    if(files.isEmpty()) return; // 如果没选文件，直接返回

    m_playlist.clear();         // 清空旧列表
    m_model->clear();           // 清空界面列表
    m_currentIndex = -1;        // 重置当前播放索引

    // 遍历所有选中的歌曲
    for(QString file : files){
        m_playlist.append(QUrl::fromLocalFile(file)); // 添加到播放列表
        QStandardItem *item = new QStandardItem(getSongName(file)); // 创建列表项
        m_model->appendRow(item); // 添加到界面显示
    }
}

// ===================== 根据索引播放 =====================
void MainWindow::playByIndex(int index)
{
    // 判断索引是否越界
    if(index <0 || index >= m_playlist.size()) return;

    m_currentIndex = index;                 // 更新当前播放索引
    m_player->setSource(m_playlist[m_currentIndex]); // 设置播放源
    m_player->play();                                    // 开始播放

    // 在label显示歌曲名
    ui->label_name->setText(getSongName(m_playlist[m_currentIndex].toLocalFile()));
}

// ===================== 播放按钮 =====================
void MainWindow::on_PLayer_clicked()
{
    if(m_playlist.isEmpty()) return; // 无歌曲则返回

    if(m_currentIndex == -1)         // 如果还没播放过
        playByIndex(0);               // 播放第一首
    else
        m_player->play();             // 继续播放
}

// ===================== 暂停按钮 =====================
void MainWindow::on_Pause_clicked()
{
    m_player->pause(); // 暂停播放
}

// ===================== 停止按钮 =====================
void MainWindow::on_stop_clicked()
{
    m_player->stop(); // 停止播放
}

// ===================== 上一首 =====================
void MainWindow::on_prev_clicked()
{
    if(m_playlist.isEmpty()) return;

    m_currentIndex--; // 索引-1
    if(m_currentIndex <0) // 如果已经是第一首，跳到最后一首
        m_currentIndex = m_playlist.size()-1;

    playByIndex(m_currentIndex); // 播放
}

// ===================== 下一首 =====================
void MainWindow::on_next_clicked()
{
    if(m_playlist.isEmpty()) return;

    m_currentIndex++; // 索引+1
    if(m_currentIndex >= m_playlist.size()) // 如果是最后一首，跳回第一首
        m_currentIndex =0;

    playByIndex(m_currentIndex); // 播放
}

// ===================== 静音按钮 =====================
void MainWindow::on_volumm_clicked()
{
    // 切换静音状态
    m_audioOutput->setMuted(!m_audioOutput->isMuted());
}

// ===================== 定时器：更新进度条 =====================
void MainWindow::updateProgress()
{
    qint64 total = m_player->duration();   // 获取歌曲总时长(ms)
    qint64 now = m_player->position();     // 获取当前播放位置(ms)

    if(total >0){ // 有歌曲在播放
        // 计算百分比 0~100
        ui->silider_spead->setValue((now *100)/total);

        // 显示时间：当前秒 / 总秒
        QString t = QString::number(now/1000) + "s / " + QString::number(total/1000)+"s";
        ui->time->setText(t);
    }
}

// ===================== 一首歌播放完毕自动切歌 =====================
void MainWindow::onMediaEnd()
{
    on_next_clicked(); // 直接调用下一首
}

// ===================== 音量滑动条 =====================
void MainWindow::on_silider_volumm_valueChanged(int value)
{
    m_audioOutput->setVolume(value / 100.0); // 范围 0.0 ~ 1.0
}

// ===================== 点击列表切歌 =====================
void MainWindow::onListClicked(const QModelIndex &index)
{
    playByIndex(index.row()); // 播放点击那一行
}
