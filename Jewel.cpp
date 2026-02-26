#include "Jewel.h"

Jewel::Jewel(int x, int y, QWidget *parent)
	: x_(x), y_(y), type_(1), QMainWindow(parent)
{
	// 使用随机设备作为种子
	std::random_device rd;

	// 使用 Mersenne Twister 引擎和分布
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> distribution(RED, GOLDEN);
	type_ = distribution(gen);
	ui.setupUi(this);
}



Jewel::~Jewel()
{}

double Jewel::x()		//获取宝石x坐标
{
	return x_;
}

double Jewel::y()		//获取宝石y坐标
{
	return y_;
}

int Jewel::type()		 //获取宝石类型
{
	return type_;
}

void Jewel::setx(const double& x)		//设置宝石x坐标
{
	x_ = x;
}

void Jewel::sety(const double& y)		//设置宝石y坐标
{
	y_ = y;
}

void Jewel::settype(const int& type)	//设置宝石类型
{
	type_ = type;
}
