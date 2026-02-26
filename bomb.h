#pragma once
#include <QMainWindow>
#include <iostream>

using namespace std;

class bomb : public QMainWindow
{
    Q_OBJECT

public:
    bomb() : x_(0), y_(0), type_(0) {}		// 默认构造函数
    bomb(int x, int y, int type, QWidget* parent = nullptr) : x_(x), y_(y), type_(type) {};
    bomb(int x, int y, QWidget* parent = nullptr);
    ~bomb();
    double x();    //获取炸弹x坐标
    double y();    //获取炸弹y坐标
    void setx(const double& x);    //设置炸弹x坐标
    void sety(const double& y);    //设置炸弹y坐标

private:
    Ui::JewelClass ui;
    double x_;	//记录炸弹x坐标
    double y_;	//记录炸弹y坐标
};