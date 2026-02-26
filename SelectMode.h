#pragma once

#include <QMainWindow>
#include <iostream>
#include <QMouseEvent>
#include <qDebug>
#include <qpainter.h>
#include "ui_SelectMode.h"

class SelectMode : public QMainWindow
{
	Q_OBJECT

public:
	SelectMode(QWidget *parent = nullptr);
	~SelectMode();

protected:
    bool eventFilter(QObject* obj, QEvent* event) override {
        if (obj == ui.challenge) {
            if (event->type() == QEvent::Enter) {
                // 当鼠标进入按钮时，改变按钮的字体颜色
                QString style = ui.challenge->styleSheet() + "color: rgb(255, 255, 255);";
                ui.challenge->setStyleSheet(style);
                update();
            }
            else if (event->type() == QEvent::Leave) {
                // 当鼠标离开按钮时，恢复按钮的默认字体颜色
                ui.challenge->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
                update();
            }

            // 继续处理事件
            return QWidget::eventFilter(obj, event);
        }
        if (obj == ui.limit_time) {
            if (event->type() == QEvent::Enter) {
                // 当鼠标进入按钮时，改变按钮的字体颜色
                QString style = ui.limit_time->styleSheet() + "color: rgb(255, 255, 255);";
                ui.limit_time->setStyleSheet(style);
                update();
            }
            else if (event->type() == QEvent::Leave) {
                // 当鼠标离开按钮时，恢复按钮的默认字体颜色
                ui.limit_time->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
                update();
            }

            // 继续处理事件
            return QWidget::eventFilter(obj, event);
        }
    }
private:
    void SelectMode::paintEvent(QPaintEvent* e)
    {
        QPainter painter(this);

        painter.drawPixmap(0, 0, this->width(), this->height(), QPixmap("background.png"));
        QPixmap buttonPixmap("Button.png");
        if (buttonPixmap.isNull()) {
            qDebug() << "Failed to load button image";
        }
        else {
            painter.drawPixmap(ui.limit_time->x(), ui.limit_time->y(), ui.limit_time->width(), ui.limit_time->height(), buttonPixmap);
            painter.drawPixmap(ui.challenge->x(), ui.challenge->y(), ui.challenge->width(), ui.challenge->height(), buttonPixmap);
        }
    }
	Ui::SelectModeClass ui;
};
