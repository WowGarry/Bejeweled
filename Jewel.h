#pragma once

#include <QMainWindow>
#include <iostream>
#include <random>
#include "ui_Jewel.h"
#include "commen.h"


using namespace std;

class Jewel : public QMainWindow
{
	Q_OBJECT

public:
	Jewel() : x_(0), y_(0), type_(0) {}		// 默认构造函数
    Jewel(int x, int y, int type, QWidget* parent = nullptr): x_(x), y_(y), type_(type) {};
    Jewel(int x, int y, QWidget *parent = nullptr);
    Jewel& operator=(Jewel&& other) noexcept {
        if (this != &other) {
            // 移动成员变量
            x_ = other.x_;
            y_ = other.y_;
            type_ = other.type_;

            // 在移动赋值后，将原对象的成员重置为默认值，以避免析构时重复释放资源
            other.x_ = 0;
            other.y_ = 0;
            other.type_ = 0;
        }
        return *this;
    }
	~Jewel();
    double x();    //获取宝石x坐标
    double y();    //获取宝石y坐标
    int type();     //获取宝石类型
    void setx(const double& x);    //设置宝石x坐标
    void sety(const double& y);    //设置宝石y坐标
    void settype(const int& type); //设置宝石类型
        
private:
	Ui::JewelClass ui;
    double x_;	//记录宝石x坐标
    double y_;	//记录宝石y坐标
    int type_;	//记录宝石类型
};
