#pragma once

#include <QMainWindow>
#include <iostream>
#include <random>
#include "ui_Jewel.h"
#include "commen.h"


using namespace std;

class toools : public QMainWindow
{
    Q_OBJECT

public:
    ~tools() :
    int type();    
    void settype(const int& type); 
    void sapde(,) {}

private:
    Ui::JewelClass ui;
    int type_;	//记录道具类型
}; 
