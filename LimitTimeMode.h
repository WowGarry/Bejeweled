#pragma once

#include <QtWidgets/QMainWindow>
#include <QMediaPlayer>
#include <iostream>
#include <QMouseEvent>
#include <chrono>
#include <thread>
#include <qDebug>
#include <qpainter.h>
#include <QPoint>
#include <qtimer.h>
#include <cmath>
#include "ui_LimitTimeMode.h"
#include "Jewel.h"
#include "commen.h"

class Jewel;
class Bejeweled;
class LimitTimeMode : public QMainWindow
{
	Q_OBJECT

public:
	LimitTimeMode(Bejeweled* bejeweled, QWidget* parent = nullptr);
	~LimitTimeMode();
	bool Hint();		//提示
	bool iseliminable();	//判断是否可消除

	void swap(Jewel& a, Jewel& b);	//交换宝石
	void eliminate();	//消除宝石,可消除返回是，不可消除返回非
	void fill();		//填充宝石(包含宝石下落以及新的宝石添加)
	void Refresh();		//刷新宝石

protected:
	bool eventFilter(QObject* obj, QEvent* event) override {
		if (obj == ui.tip) {
			if (event->type() == QEvent::Enter) {
				// 当鼠标进入按钮时，改变按钮的字体颜色
				QString style = ui.tip->styleSheet() + "color: rgb(255, 255, 255);";
				ui.tip->setStyleSheet(style);
				update();
			}
			else if (event->type() == QEvent::Leave) {
				// 当鼠标离开按钮时，恢复按钮的默认字体颜色
				ui.tip->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
				update();
			}

			// 继续处理事件
			return QWidget::eventFilter(obj, event);
		}
		if (obj == ui.pause) {
			if (event->type() == QEvent::Enter) {
				// 当鼠标进入按钮时，改变按钮的字体颜色
				QString style = ui.pause->styleSheet() + "color: rgb(255, 255, 255);";
				ui.pause->setStyleSheet(style);
				update();
			}
			else if (event->type() == QEvent::Leave) {
				// 当鼠标离开按钮时，恢复按钮的默认字体颜色
				ui.pause->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
				update();
			}

			// 继续处理事件
			return QWidget::eventFilter(obj, event);
		}
	}

private:
	Ui::LimitTimeModeClass ui;
	friend class Bejeweled;
	QTimer* timer_swap;
	QTimer* timer_fall;
	QTimer* timer_elimi;
	Bejeweled* bejeweled;
	QMediaPlayer* mediaPlayer_eliminate;//设置消除音效
	QMediaPlayer* mediaPlayer_swap;//设置交换音效
	QMediaPlayer* mediaPlayer_fall;//设置下落音效
	QMediaPlayer* mediaPlayer_collision;//设置碰撞音效

	double currentTime_swap;
	double currentTime_fall;
	double currentTime_elimi;
	
	int select1_x;	//选中的第一个宝石x坐标
	int select1_y;	//选中的第一个宝石y坐标
	int select2_x;	//选中的第二个宝石x坐标
	int select2_y;	//选中的第二个宝石y坐标
	int rocket_x=-1;	//记录火箭实时x坐标（但实际上不会变）
	int rocket_y=-1;	//记录火箭实时y坐标
	int situation;	//游戏的状态（已选中、未选中、消除、下落、结束等）
	vector<pair<pair<QPoint, QPoint>,int>> movePoint;
	vector<QPoint> elimi;
	Jewel*** frame;		//用于存储游戏框架，8×8的布局
	Jewel*** memeoryFrame;//用于存储上次游戏框架，实现时光胶囊道具功能
	Jewel*** frameAbove;	//用于放置新生成的宝石
	elimi;
};
