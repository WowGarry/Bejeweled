#pragma execution_character_set("utf-8")
#pragma once

#include <QtWidgets/QMainWindow>
#include <QMediaPlayer>
#include <iostream>
#include <QSlider>
#include <QMouseEvent>
#include <qDebug>
#include <qpainter.h>
#include <qtimer.h>
#include "commen.h"
#include "LimitTimeMode.h"
#include "ui_Bejeweled.h"

class Bejeweled : public QMainWindow
{
    Q_OBJECT

public:
    Bejeweled(QWidget *parent = nullptr);
    ~Bejeweled();
    int getGameMusic();
  

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private:
    void Bejeweled::paintEvent(QPaintEvent* e);
	void mousePressEvent(QMouseEvent* event) override;
    int window_situation;       //用于设置游戏显示模式
    int gameMusic;      //用于设置游戏音量大小
	LimitTimeMode* p_LimitTimeMode;
    QString background;
    QPixmap pixmap_button;
    QPixmap pixmap_background;
    QPixmap pixmap_purple;
    QPixmap pixmap_blue;
    QPixmap pixmap_red;
    QPixmap pixmap_green;
    QPixmap pixmap_yellow;
    QPixmap pixmap_cyan;
    QPixmap pixmap_golden;
    QPixmap pixmap_purple_select;
    QPixmap pixmap_blue_select;
    QPixmap pixmap_red_select;
    QPixmap pixmap_green_select;
    QPixmap pixmap_yellow_select;
    QPixmap pixmap_cyan_select;
    QPixmap pixmap_golden_select;
    QPixmap pixmap_book;
    QPixmap pixmap_time;
    QMediaPlayer* mediaPlayer_background;//设置背景音乐

    void preLoadImage();
    Ui::BejeweledClass ui;

public slots:
    void StartGame(); 
    void Limit_Time_Mode(); 
    void current_Time_fall();
    void current_Time_swap();
    void current_Time_elimi();
    void set();
    void fullScreenMode();
    void windowMode();
    void setScreen();
    void returnToMain();
    void setBackgroundMusic();
    void setGameMusic();
    void quit();
    void pause();
    void continueGame();
    void backMain();
    void help();
    void about();
    void help_back();
    void about_back();
    void forest();
    void cave();
    void church();
    void fairyland();
    void rankings();
    void tip();
};



