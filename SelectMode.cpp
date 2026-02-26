#include "SelectMode.h"

SelectMode::SelectMode(QWidget *parent)
	: QMainWindow(parent)
{
	ui.setupUi(this);
	// 安装事件过滤器
	ui.limit_time->installEventFilter(this);
	ui.challenge->installEventFilter(this);
}

SelectMode::~SelectMode()
{}
