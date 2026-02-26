#include "Bejeweled.h"

Bejeweled::Bejeweled(QWidget *parent)
    :QMainWindow(parent),p_LimitTimeMode(nullptr), window_situation(WINDOWMODE), gameMusic(50), background("image//fairyland.jpg")
{
    ui.setupUi(this);
    connect(ui.Start, SIGNAL(clicked()), this, SLOT(StartGame()));
    connect(ui.limit_time, SIGNAL(clicked()), this, SLOT(Limit_Time_Mode()));
    // 安装事件过滤器
    ui.Help->installEventFilter(this);
    ui.About->installEventFilter(this);
    ui.Set->installEventFilter(this);
    ui.Start->installEventFilter(this);
    ui.limit_time->installEventFilter(this);
    ui.challenge->installEventFilter(this);
	ui.Quit->installEventFilter(this);
	ui.Tip->installEventFilter(this);
	ui.Pause->installEventFilter(this);
	ui.continueGame->installEventFilter(this);
	ui.backMain->installEventFilter(this);
	ui.help_back->installEventFilter(this);
	ui.about_back->installEventFilter(this);

	mediaPlayer_background = new QMediaPlayer(this);
	mediaPlayer_background->setMedia(QUrl::fromLocalFile("music//Richard Clayderman.wav"));//设置音乐的资源文件
	mediaPlayer_background->setVolume(50);//音量
	mediaPlayer_background->play();

	ui.backgroundMusic->setValue(50);
	ui.background_music->setText(QString::number(50));

	ui.gameMusic->setValue(30);
	ui.game_music->setText(QString::number(30));

	connect(ui.backgroundMusic, &QSlider::valueChanged, this, &Bejeweled::setBackgroundMusic);
	connect(ui.gameMusic, &QSlider::valueChanged, this, &Bejeweled::setGameMusic);

	preLoadImage();
}

Bejeweled::~Bejeweled(){}

void Bejeweled::preLoadImage() {
	// 创建 QPixmap 对象并加载本地图片
	pixmap_background.load(background);
	pixmap_purple.load("image//purple.png");
	pixmap_blue.load("image//blue.png");
	pixmap_red.load("image//red.png");
	pixmap_green.load("image//green.png");
	pixmap_yellow.load("image//yellow.png");
	pixmap_cyan.load("image//cyan.png");
	pixmap_golden.load("image//golden.png");

	pixmap_purple_select.load("image//purple_select.png");
	pixmap_blue_select.load("image//blue_select.png");
	pixmap_red_select.load("image//red_select.png");
	pixmap_green_select.load("image//green_select.png");
	pixmap_yellow_select.load("image//yellow_select.png");
	pixmap_cyan_select.load("image//cyan_select.png");
	pixmap_golden_select.load("image//golden_select.png");
	pixmap_button.load("image//Button.png");
	pixmap_book.load("image//book.png");
	pixmap_time.load("image//time.png");
	// 强制重绘，以便在预加载完成后刷新界面
	update();
}

bool Bejeweled::eventFilter(QObject* obj, QEvent* event){
	if (obj == ui.About) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.About->styleSheet() + "color: rgb(255, 255, 255);";
			ui.About->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.About->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.Help) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.Help->styleSheet() + "color: rgb(255, 255, 255);";
			ui.Help->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.Help->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.Set) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.Set->styleSheet() + "color: rgb(255, 255, 255);";
			ui.Set->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.Set->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.Start) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.Start->styleSheet() + "color: rgb(255, 255, 255);";
			ui.Start->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.Start->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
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
	if (obj == ui.Quit) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.Quit->styleSheet() + "color: rgb(255, 255, 255);";
			ui.Quit->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.Quit->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.Tip) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.Tip->styleSheet() + "color: rgb(255, 255, 255);";
			ui.Tip->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.Tip->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.Pause) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.Pause->styleSheet() + "color: rgb(255, 255, 255);";
			ui.Pause->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.Pause->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.continueGame) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.continueGame->styleSheet() + "color: rgb(255, 255, 255);";
			ui.continueGame->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.continueGame->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.backMain) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.backMain->styleSheet() + "color: rgb(255, 255, 255);";
			ui.backMain->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.backMain->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.help_back) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.help_back->styleSheet() + "color: rgb(255, 255, 255);";
			ui.help_back->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.help_back->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
	if (obj == ui.about_back) {
		if (event->type() == QEvent::Enter) {
			// 当鼠标进入按钮时，改变按钮的字体颜色
			QString style = ui.about_back->styleSheet() + "color: rgb(255, 255, 255);";
			ui.about_back->setStyleSheet(style);
			update();
		}
		else if (event->type() == QEvent::Leave) {
			// 当鼠标离开按钮时，恢复按钮的默认字体颜色
			ui.about_back->setStyleSheet("background-color: rgba(255, 255, 255, 0);");
			update();
		}

		// 继续处理事件
		return QWidget::eventFilter(obj, event);
	}
}

void Bejeweled::paintEvent(QPaintEvent * e)
{	
	QPainter painter(this);
	switch (ui.stackedWidget->currentIndex()) {
		case MAIN:		//主菜单
		{
			painter.drawPixmap(0, 0, this->width(), this->height(), pixmap_background);
			painter.drawPixmap(ui.Help->x() + this->width() * 9.0 / 800.0, ui.Help->y() + this->height() * 9.0 / 600.0, ui.Help->width(), ui.Help->height(), pixmap_button);
			painter.drawPixmap(ui.Start->x() + this->width() * 9.0 / 800.0, ui.Start->y() + this->height() * 9.0 / 600.0, ui.Start->width(), ui.Start->height(), pixmap_button);
			painter.drawPixmap(ui.About->x() + this->width() * 9.0 / 800.0, ui.About->y() + this->height() * 9.0 / 600.0, ui.About->width(), ui.About->height(), pixmap_button);
			painter.drawPixmap(ui.Set->x() + this->width() * 9.0 / 800.0, ui.Set->y() + this->height() * 9.0 / 600.0, ui.Set->width(), ui.Set->height(), pixmap_button);
			painter.drawPixmap(ui.Quit->x() + this->width() * 9.0 / 800.0, ui.Quit->y() + this->height() * 9.0 / 600.0, ui.Quit->width(), ui.Quit->height(), pixmap_button);
			break;
		}
		case SELECTMODE:	//选择模式
		{
			painter.drawPixmap(0, 0, this->width(), this->height(), pixmap_background);
			painter.drawPixmap(ui.limit_time->x() + this->width() * 9.0 / 800.0, ui.limit_time->y() + this->height() * 9.0 / 600.0, ui.limit_time->width(), ui.limit_time->height(), pixmap_button);
			painter.drawPixmap(ui.challenge->x() + this->width() * 9.0 / 800.0, ui.challenge->y() + this->height() * 9.0 / 600.0, ui.challenge->width(), ui.challenge->height(), pixmap_button);
			break;
		}
		case LIMITTIMEMODE:		//限时模式
		{
			ui.Tip->setGeometry(this->width() * 3.0 / 4.0, this->height() * 1.0 / 8.0, this->width() * 1.0 / 4.0, this->height() * 1.0 / 8.0);
			ui.Pause->setGeometry(this->width() * 3.0 / 4.0, this->height() * 1.0 / 4.0, this->width() * 1.0 / 4.0, this->height() * 1.0 / 8.0);
			ui.time->setGeometry(this->width() * 3.0 / 4.0, this->height() * 7.0 / 8.0, this->width() * 0.25, this->height() * 1.0 / 40.0);
			ui.time_label->setGeometry(this->width() * 3.0 / 4.0, this->height() * 2.0 / 4.0, this->width() * 0.25, this->height() * 3.0 / 8.0);
			int wide = this->width() * 0.75 * 3 / (cols * 3 + cols + 1);
			int height = this->height() * 3 / (rows * 3 + rows + 1);
			QPainter painter(this);
			painter.drawPixmap(0, 0, this->width(), this->height(), pixmap_background);
			painter.drawPixmap(ui.Pause->x() + this->width() * 9.0 / 800.0, ui.Pause->y() + this->height() * 9.0 / 600.0, ui.Pause->width(), ui.Pause->height(), pixmap_button);
			painter.drawPixmap(ui.Tip->x() + this->width() * 9.0 / 800.0, ui.Tip->y() + this->height() * 9.0 / 600.0, ui.Tip->width(), ui.Tip->height(), pixmap_button);
			painter.drawPixmap(ui.time_label->x() + this->width() * 9.0 / 800.0, ui.time_label->y() + this->height() * 9.0 / 600.0, ui.time_label->width(), ui.time_label->height(), pixmap_time);

			switch (p_LimitTimeMode->situation) {
				case UNSELECTED:		//未选择状态
				{
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * p_LimitTimeMode->frame[x][y]->y() + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * p_LimitTimeMode->frame[x][y]->x() + 1) / static_cast<double>(rows * 3 + rows + 1);
							switch (p_LimitTimeMode->frame[x][y]->type()) {
							case PURPLE: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_purple);
								break;
							}
							case BLUE: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_blue);
								break;
							}
							case RED: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_red);
								break;
							}
							case GREEN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_green);
								break;
							}
							case YELLOW: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_yellow);
								break;
							}
							case CYAN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_cyan);
								break;
							}
							case GOLDEN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_golden);
								break;
							}
							}
						}
					}
					break;
				}
				case SELECTED:		//已选择状态
				{
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * p_LimitTimeMode->frame[x][y]->y() + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * p_LimitTimeMode->frame[x][y]->x() + 1) / static_cast<double>(rows * 3 + rows + 1);
							if (x != p_LimitTimeMode->select1_x || y != p_LimitTimeMode->select1_y) {
								switch (p_LimitTimeMode->frame[x][y]->type()) {
								case PURPLE: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_purple);
									break;
								}
								case BLUE: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_blue);
									break;
								}
								case RED: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_red);
									break;
								}
								case GREEN: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_green);
									break;
								}
								case YELLOW: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_yellow);
									break;
								}
								case CYAN: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_cyan);
									break;
								}
								case GOLDEN: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_golden);
									break;
								}
								}
							}
							else {
								start_x = this->width() * 0.75 * (4 * p_LimitTimeMode->frame[x][y]->y() + 1) / static_cast<double>(cols * 3 + cols + 1);
								start_y = this->height() * (4 * p_LimitTimeMode->frame[x][y]->x() + 1) / static_cast<double>(rows * 3 + rows + 1);
								switch (p_LimitTimeMode->frame[x][y]->type()) {
								case PURPLE: {
									painter.drawPixmap(start_x, start_y, wide, height, QPixmap(pixmap_purple_select));
									break;
								}
								case BLUE: {
									painter.drawPixmap(start_x, start_y, wide, height, QPixmap(pixmap_blue_select));
									break;
								}
								case RED: {
									painter.drawPixmap(start_x, start_y, wide, height, QPixmap(pixmap_red_select));
									break;
								}
								case GREEN: {
									painter.drawPixmap(start_x, start_y, wide, height, QPixmap(pixmap_green_select));
									break;
								}
								case YELLOW: {
									painter.drawPixmap(start_x, start_y, wide, height, QPixmap(pixmap_yellow_select));
									break;
								}
								case CYAN: {
									painter.drawPixmap(start_x, start_y, wide, height, QPixmap(pixmap_cyan_select));
									break;
								}
								case GOLDEN: {
									painter.drawPixmap(start_x, start_y, wide, height, QPixmap(pixmap_golden_select));
									break;
								}
								}
							}
						}
					}
					break;
				}
				case SWAP:		//未选择状态
				{
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * p_LimitTimeMode->frame[x][y]->y() + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * p_LimitTimeMode->frame[x][y]->x() + 1) / static_cast<double>(rows * 3 + rows + 1);
							switch (p_LimitTimeMode->frame[x][y]->type()) {
							case PURPLE: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_purple);
								break;
							}
							case BLUE: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_blue);
								break;
							}
							case RED: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_red);
								break;
							}
							case GREEN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_green);
								break;
							}
							case YELLOW: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_yellow);
								break;
							}
							case CYAN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_cyan);
								break;
							}
							case GOLDEN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_golden);
								break;
							}
							}
						}
					}
					break;
				}
				case ELIMINATE:		//未选择状态
				{
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * p_LimitTimeMode->frame[x][y]->y() + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * p_LimitTimeMode->frame[x][y]->x() + 1) / static_cast<double>(rows * 3 + rows + 1);
							switch (p_LimitTimeMode->frame[x][y]->type()) {
							case PURPLE: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_purple);
								break;
							}
							case BLUE: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_blue);
								break;
							}
							case RED: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_red);
								break;
							}
							case GREEN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_green);
								break;
							}
							case YELLOW: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_yellow);
								break;
							}
							case CYAN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_cyan);
								break;
							}
							case GOLDEN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_golden);
								break;
							}
							}
						}
					}
					break;
				}
				case FALL:		//未选择状态
				{
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * p_LimitTimeMode->frame[x][y]->y() + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * p_LimitTimeMode->frame[x][y]->x() + 1) / static_cast<double>(rows * 3 + rows + 1);
							switch (p_LimitTimeMode->frame[x][y]->type()) {
							case PURPLE: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_purple);
								break;
							}
							case BLUE: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_blue);
								break;
							}
							case RED: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_red);
								break;
							}
							case GREEN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_green);
								break;
							}
							case YELLOW: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_yellow);
								break;
							}
							case CYAN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_cyan);
								break;
							}
							case GOLDEN: {
								painter.drawPixmap(start_x, start_y, wide, height, pixmap_golden);
								break;
							}
							}
						}
					}
					for (int x = 0; x < rows; x++) {	//画新生成的宝石
						for (int y = 0; y < cols; y++) {
							if (p_LimitTimeMode->frameAbove[x][y]->type() != EMPTY) {
								double start_x = this->width() * 0.75 * (4 * p_LimitTimeMode->frameAbove[x][y]->y() + 1) / static_cast<double>(cols * 3 + cols + 1);
								double start_y = this->height() * (4 * p_LimitTimeMode->frameAbove[x][y]->x() + 1) / static_cast<double>(rows * 3 + rows + 1);
								switch (p_LimitTimeMode->frameAbove[x][y]->type()) {
								case PURPLE: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_purple);
									break;
								}
								case BLUE: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_blue);
									break;
								}
								case RED: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_red);
									break;
								}
								case GREEN: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_green);
									break;
								}
								case YELLOW: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_yellow);
									break;
								}
								case CYAN: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_cyan);
									break;
								}
								case GOLDEN: {
									painter.drawPixmap(start_x, start_y, wide, height, pixmap_golden);
									break;
								}
								}
							}
						}
					}
					break;
				}
			}
			break;
		}
		case SET:	//设置
		{
			painter.drawPixmap(0, 0, this->width(), this->height(), pixmap_background);
			break;
		}
		case PAUSE:		//暂停界面
		{
			painter.drawPixmap(0, 0, this->width(), this->height(), pixmap_background);
			painter.drawPixmap(ui.continueGame->x() + this->width() * 9.0 / 800.0, ui.continueGame->y() + this->height() * 9.0 / 600.0, ui.continueGame->width(), ui.continueGame->height(), pixmap_button);
			painter.drawPixmap(ui.backMain->x() + this->width() * 9.0 / 800.0, ui.backMain->y() + this->height() * 9.0 / 600.0, ui.backMain->width(), ui.backMain->height(), pixmap_button);

			break;
		}
		case HELP:	//帮助界面
		{
			painter.drawPixmap(0, 0, this->width(), this->height(), pixmap_background);
			painter.drawPixmap(this->width() * 0.125, this->height() * 0.125, this->width() * 0.75, this->height() * 0.75, pixmap_book);
			ui.help_back->setGeometry(this->width() * 3.0 / 8.0, this->height() * 5.0 / 8.0, this->width() * 1.0 / 4.0, this->height() * 1.0 / 8.0);
			painter.drawPixmap(ui.help_back->x() + this->width() * 9.0 / 800.0, ui.help_back->y() + this->height() * 9.0 / 600.0, ui.help_back->width(), ui.help_back->height(), pixmap_button);
			break;
		}
		case ABOUT:	//帮助界面
		{
			painter.drawPixmap(0, 0, this->width(), this->height(), pixmap_background);
			painter.drawPixmap(this->width() * 0.125, this->height() * 0.125, this->width() * 0.75, this->height() * 0.75, pixmap_book);
			ui.about_back->setGeometry(this->width() * 3.0 / 8.0, this->height() * 5.0 / 8.0, this->width() * 1.0 / 4.0, this->height() * 1.0 / 8.0);
			painter.drawPixmap(ui.about_back->x() + this->width() * 9.0 / 800.0, ui.about_back->y() + this->height() * 9.0 / 600.0, ui.about_back->width(), ui.about_back->height(), pixmap_button);

			break;
		}
	}
}

void Bejeweled::mousePressEvent(QMouseEvent* event)
{
	switch (ui.stackedWidget->currentIndex())
	{
		case LIMITTIMEMODE: {
			// 获取鼠标按下的位置
			QPoint releasePos = event->pos();
			switch (p_LimitTimeMode->situation) {
				case UNSELECTED: {
					// 检查释放位置是否在宝石的区域内
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * y + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * x + 1) / static_cast<double>(rows * 3 + rows + 1);
							int wide = this->width() * 0.75 * 3 / (cols * 3 + cols + 1);
							int height = this->height() * 3 / (rows * 3 + rows + 1);
							QRect interestRect(start_x, start_y, wide, height);			// 定义宝石的区域
							if (interestRect.contains(releasePos) && p_LimitTimeMode->frame[x][y]->type() != EMPTY) {
								p_LimitTimeMode->select1_x = x;
								p_LimitTimeMode->select1_y = y;
								p_LimitTimeMode->situation = SELECTED;
								update();
								break;
							}
						}
					}
					break;
				}
				case SELECTED: {
					// 检查释放位置是否在宝石的区域内
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * y + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * x + 1) / static_cast<double>(rows * 3 + rows + 1);
							int wide = this->width() * 0.75 * 3 / (cols * 3 + cols + 1);
							int height = this->height() * 3 / (rows * 3 + rows + 1);
							QRect interestRect(start_x, start_y, wide, height);			// 定义宝石的区域
							if (interestRect.contains(releasePos)) {
								if (((x == p_LimitTimeMode->select1_x && abs(y - p_LimitTimeMode->select1_y) == 1) || (y == p_LimitTimeMode->select1_y && (abs(x - p_LimitTimeMode->select1_x) == 1))) && p_LimitTimeMode->frame[x][y]->type() != EMPTY) {
									p_LimitTimeMode->select2_x = x;
									p_LimitTimeMode->select2_y = y;
									p_LimitTimeMode->swap(*p_LimitTimeMode->frame[p_LimitTimeMode->select1_x][p_LimitTimeMode->select1_y], *p_LimitTimeMode->frame[p_LimitTimeMode->select2_x][p_LimitTimeMode->select2_y]);
								}
								else {
									p_LimitTimeMode->situation = UNSELECTED;
								}
								update();
								break;
							}
						}
					}
					break;
				}
				case SPADESELECTED: {//铲子道具⛏
					// 检查释放位置是否在宝石的区域内
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * y + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * x + 1) / static_cast<double>(rows * 3 + rows + 1);
							int wide = this->width() * 0.75 * 3 / (cols * 3 + cols + 1);
							int height = this->height() * 3 / (rows * 3 + rows + 1);
							QRect interestRect(start_x, start_y, wide, height);			// 定义宝石的区域
							if (interestRect.contains(releasePos) && p_LimitTimeMode->frame[x][y]->type() != EMPTY) {
								p_LimitTimeMode->elimi.emplace_back(x,y);
								p_LimitTimeMode->timer_elimi->start();
								update();
								//TODO
								break;
							}
						}
					}
					break;
				}
				case BOMBSELECTED: {//炸弹道具💣
					// 检查释放位置是否在宝石的区域内
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * y + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * x + 1) / static_cast<double>(rows * 3 + rows + 1);
							int wide = this->width() * 0.75 * 3 / (cols * 3 + cols + 1);
							int height = this->height() * 3 / (rows * 3 + rows + 1);
							QRect interestRect(start_x, start_y, wide, height);			// 定义宝石的区域
							if (interestRect.contains(releasePos) && p_LimitTimeMode->frame[x][y]->type() != EMPTY) {
								for (int i = x - 1; i < x + 2; i++) {
									foe(int j = y - 1; j < y + 2; j++) {
										if (i >= 0 && j >= 0) {
											p_LimitTimeMode->elimi.emplace_back(i, j);
										}
									}
								}
								p_LimitTimeMode->timer_elimi->start();
								update();
								break;
							}
						}
					}
					break;
				}
				case ROCKETSELECTED: {//火箭道具🚀
					// 检查释放位置是否在宝石的区域内
					for (int x = 0; x < rows; x++) {
						for (int y = 0; y < cols; y++) {
							double start_x = this->width() * 0.75 * (4 * y + 1) / static_cast<double>(cols * 3 + cols + 1);
							double start_y = this->height() * (4 * x + 1) / static_cast<double>(rows * 3 + rows + 1);
							int wide = this->width() * 0.75 * 3 / (cols * 3 + cols + 1);
							int height = this->height() * 3 / (rows * 3 + rows + 1);
							QRect interestRect(start_x, start_y, wide, height);			// 定义宝石的区域
							if (interestRect.contains(releasePos) && p_LimitTimeMode->frame[x][y]->type() != EMPTY) {
								p_LimitTimeMode->rocket_x = x;
								p_LimitTimeMode->rocket_y = y;
								update();//TODO放置火箭图标
								break;
							}
						}
					}
					break;
				}
				case REGRETSELECTED: {//时光胶囊道具💊
					for (int i = 0; i < rows; i++) {
						for (int j = 0; j < cols; j++) {
							p_LimitTimeMode->frame[i][j] = memoryFrame[i][j];
						}
					}
					update();
					break;
				}
			}				
			break;
		}
	}
}

void Bejeweled::Limit_Time_Mode() {
	p_LimitTimeMode = new LimitTimeMode(this);
	ui.stackedWidget->setCurrentIndex(LIMITTIMEMODE);
}

void Bejeweled::StartGame() {
	ui.stackedWidget->setCurrentIndex(SELECTMODE);
};

void Bejeweled::set()
{
	ui.stackedWidget->setCurrentIndex(SET);
}

void Bejeweled::fullScreenMode() {
	window_situation = FULLSCREENMODE;
}

void Bejeweled::windowMode() {
	window_situation = WINDOWMODE;
}

void Bejeweled::current_Time_swap() {
	p_LimitTimeMode->currentTime_swap++;
	for (int i = 0; i < p_LimitTimeMode->movePoint.size(); i++) {
		p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[i].first.first.x()][p_LimitTimeMode->movePoint[i].first.first.y()]->setx(p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[i].first.first.x()][p_LimitTimeMode->movePoint[i].first.first.y()]->x() + (p_LimitTimeMode->movePoint[i].first.second.x() - p_LimitTimeMode->movePoint[i].first.first.x()) * 1.0 / 25.0);
		p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[i].first.first.x()][p_LimitTimeMode->movePoint[i].first.first.y()]->sety(p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[i].first.first.x()][p_LimitTimeMode->movePoint[i].first.first.y()]->y() + (p_LimitTimeMode->movePoint[i].first.second.y() - p_LimitTimeMode->movePoint[i].first.first.y()) * 1.0 / 25.0);

		update();
	}
	if (p_LimitTimeMode->currentTime_swap >= 25.0) {
		p_LimitTimeMode->timer_swap->stop();
		p_LimitTimeMode->currentTime_swap = 0;
		int tyep_swap = p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[0].first.first.x()][p_LimitTimeMode->movePoint[0].first.first.y()]->type();
		p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[0].first.first.x()][p_LimitTimeMode->movePoint[0].first.first.y()]->settype(p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[0].first.second.x()][p_LimitTimeMode->movePoint[0].first.second.y()]->type());
		p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[0].first.second.x()][p_LimitTimeMode->movePoint[0].first.second.y()]->settype(tyep_swap);

		for (int i = 0; i < p_LimitTimeMode->movePoint.size(); i++) {
			p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[i].first.first.x()][p_LimitTimeMode->movePoint[i].first.first.y()]->setx(p_LimitTimeMode->movePoint[i].first.first.x());
			p_LimitTimeMode->frame[p_LimitTimeMode->movePoint[i].first.first.x()][p_LimitTimeMode->movePoint[i].first.first.y()]->sety(p_LimitTimeMode->movePoint[i].first.first.y());
			update();
		}

		cout << p_LimitTimeMode->iseliminable() << endl;
		if (p_LimitTimeMode->iseliminable()) {
				p_LimitTimeMode->eliminate();
		}
		else {
			p_LimitTimeMode->situation = UNSELECTED;
		}
	}
}

void Bejeweled::current_Time_fall()
{
	p_LimitTimeMode->currentTime_fall++;
	cout << p_LimitTimeMode->currentTime_fall << endl;
	for (auto it = p_LimitTimeMode->movePoint.begin(); it != p_LimitTimeMode->movePoint.end(); ) {
		if (it->first.first.x() < 0) {	//表示是新生成的
			switch (it->second) {
			case 0: {
				if (
					p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->x() + p_LimitTimeMode->currentTime_fall * 0.001 <= it->first.second.x()) {
					p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->setx(p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->x() + p_LimitTimeMode->currentTime_fall * 0.001);
				}
				else {
					p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->setx(it->first.second.x());
					it->second = 1;
				}
				it++;
				update();
				break;
			}
			case 1: {
				if (p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->x() - p_LimitTimeMode->currentTime_fall * 0.001 >= it->first.second.x() - 0.18) {
					p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->setx(p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->x() - p_LimitTimeMode->currentTime_fall * 0.001);
				}
				else {
					p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->setx(it->first.second.x() - 0.18);
					it->second = 2;
				}
				it++;
				update();
				break;
			}
			case 2: {
				if (p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->x() + p_LimitTimeMode->currentTime_fall * 0.001 <= it->first.second.x()) {
					p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->setx(p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->x() + p_LimitTimeMode->currentTime_fall * 0.001);
					it++;
				}
				else {
					int swapType = p_LimitTimeMode->frame[it->first.second.x()][it->first.second.y()]->type();
					p_LimitTimeMode->frame[it->first.second.x()][it->first.second.y()]->settype(p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->type());
					p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->settype(swapType);

					p_LimitTimeMode->frameAbove[it->first.first.x() + rows][it->first.first.y()]->setx(it->first.first.x() + rows);
					p_LimitTimeMode->frame[it->first.second.x()][it->first.second.y()]->setx(it->first.second.x());

					it = p_LimitTimeMode->movePoint.erase(it);
				}
				update();
				break;
			}
			}
		}

		else {
			switch (it->second) {
				case 0: {
					if (p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->x() + p_LimitTimeMode->currentTime_fall * 0.001 <= it->first.second.x()) {
						p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->setx(p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->x() + p_LimitTimeMode->currentTime_fall * 0.001);
					}
					else {
						p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->setx(it->first.second.x());
						it->second = 1;
					}
					it++;
					update();
					break;
				}
				case 1: {
					if (p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->x() - p_LimitTimeMode->currentTime_fall * 0.001 >= it->first.second.x() - 0.18) {
						p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->setx(p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->x() - p_LimitTimeMode->currentTime_fall * 0.001);
					}
					else {
						p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->setx(it->first.second.x() - 0.18);
						it->second = 2;
					}
					it++;
					update();
					break;
				}
				case 2: {
					if (p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->x() + p_LimitTimeMode->currentTime_fall * 0.001 <= it->first.second.x()) {
						p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->setx(p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->x() + p_LimitTimeMode->currentTime_fall * 0.001);
						it++;
					}
					else {
						int swapType = p_LimitTimeMode->frame[it->first.second.x()][it->first.second.y()]->type();
						p_LimitTimeMode->frame[it->first.second.x()][it->first.second.y()]->settype(p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->type());
						p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->settype(swapType);

						p_LimitTimeMode->frame[it->first.first.x()][it->first.first.y()]->setx(it->first.first.x());
						p_LimitTimeMode->frame[it->first.second.x()][it->first.second.y()]->setx(it->first.second.x());

						it = p_LimitTimeMode->movePoint.erase(it);
					}
					update();
					break;
				}
			}
		}
		
	}
	if (p_LimitTimeMode->movePoint.empty()) {
		p_LimitTimeMode->timer_fall->stop();
		p_LimitTimeMode->currentTime_fall = 0;

		if (p_LimitTimeMode->iseliminable()) {
			p_LimitTimeMode->eliminate();
			update();
		}
		else {
			p_LimitTimeMode->situation = UNSELECTED;
			update();
		}
	}
}

void Bejeweled::current_Time_elimi(){
	p_LimitTimeMode->currentTime_elimi++;
	//TODO更新记忆数组
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			p_LimitTimeMode->memoryFrame[i][j]= p_LimitTimeMode->frame[i][j];
		}
	}
	for (int i = 0; i < p_LimitTimeMode->elimi.size(); i++) {
		//判断容器里是否有火箭宝石，即火箭道具已经被使用，消除当前火箭坐标
		if (p_LimitTimeMode->rocket_x == p_LimitTimeMode->elimi[i].x() && p_LimitTimeMode->rocket_y == p_LimitTimeMode->elimi[i].y()) {
			p_LimitTimeMode->rocket_x = -1;
			p_LimitTimeMode->rocket_y = -1;
			//TODO火箭🚀图片消除
		}
		p_LimitTimeMode->frame[p_LimitTimeMode->elimi[i].x()][p_LimitTimeMode->elimi[i].y()]->settype(EMPTY);
	}
	update();

	if (p_LimitTimeMode->currentTime_elimi >= 1.0) {
		p_LimitTimeMode->currentTime_elimi = 0;
		p_LimitTimeMode->timer_elimi->stop();
		p_LimitTimeMode->fill();		
		update();		
	}
}

void Bejeweled::returnToMain(){
	ui.stackedWidget->setCurrentIndex(MAIN);
}

void Bejeweled::setBackgroundMusic(){
	mediaPlayer_background->setVolume(ui.backgroundMusic->value());
	ui.background_music->setText(QString::number(ui.backgroundMusic->value()));
}

void Bejeweled::setGameMusic(){
	gameMusic = ui.gameMusic->value();
	ui.game_music->setText(QString::number(ui.gameMusic->value()));
}

void Bejeweled::quit(){
	exit(0);
}

void Bejeweled::pause(){
	ui.stackedWidget->setCurrentIndex(PAUSE);
}

void Bejeweled::continueGame(){
	ui.stackedWidget->setCurrentIndex(LIMITTIMEMODE);
}

void Bejeweled::backMain(){
	delete p_LimitTimeMode;
	ui.stackedWidget->setCurrentIndex(MAIN);
}

void Bejeweled::help(){
	ui.stackedWidget->setCurrentIndex(HELP);
}

void Bejeweled::about(){
	ui.stackedWidget->setCurrentIndex(ABOUT);
}

void Bejeweled::help_back(){
	ui.stackedWidget->setCurrentIndex(MAIN);
}

void Bejeweled::forest()
{
	background = "image//forest.jpg";
}

void Bejeweled::cave()
{
	background = "image//cave.bmp";
}

void Bejeweled::church()
{
	background = "image//church.bmp";
}

void Bejeweled::fairyland()
{
	background = "image//fairyland.jpg";
}

void Bejeweled::rankings()
{
	ui.stackedWidget->setCurrentIndex(RANKINGS);
}

void Bejeweled::tip()
{
	p_LimitTimeMode->Hint();
}

void Bejeweled::about_back() {
	ui.stackedWidget->setCurrentIndex(MAIN);
}

void Bejeweled::setScreen() {
	switch (window_situation) {
		case WINDOWMODE: {
			showNormal();  // 切换到窗口模式
			break;
		}
		case FULLSCREENMODE: {
			showFullScreen();  // 切换到全屏模式
			break;
		}
	}
	pixmap_background.load(background);
	update();
}

int Bejeweled::getGameMusic()
{
	return gameMusic;
}