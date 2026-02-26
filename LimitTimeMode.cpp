#include "LimitTimeMode.h"
#include "Bejeweled.h"

LimitTimeMode::LimitTimeMode(Bejeweled* bejeweled, QWidget* parent)
	: QMainWindow(parent), frame(nullptr), select1_x(0), select1_y(0), select2_x(0), 
	select2_y(0), currentTime_swap(0), currentTime_fall(0), currentTime_elimi(0), situation(UNSELECTED), bejeweled(bejeweled)
{
	
	//申请动态内存作为宝石迷阵框架
	frame = new Jewel **[rows];
	for (int i = 0; i < rows; i++) {
		frame[i] = new Jewel* [cols];
	}

	//随机布局
	for (int x = 0; x < rows; x++) {
		for (int y = 0; y < cols; y++) {
			frame[x][y] = new Jewel(x, y);
		}
	}

	frameAbove = new Jewel * *[rows];
	for (int i = 0; i < rows; i++) {
		frameAbove[i] = new Jewel * [cols];
	}

	//随机布局
	for (int x = 0; x < rows; x++) {
		for (int y = 0; y < cols; y++) {
			frameAbove[x][y] = new Jewel(x - rows, y, EMPTY);
		}
	}

	ui.setupUi(this);
	ui.tip->installEventFilter(this);
	ui.pause->installEventFilter(this);

	timer_swap = new QTimer(this);
	timer_swap->setInterval(10);
	connect(timer_swap, &QTimer::timeout, bejeweled, &Bejeweled::current_Time_swap);

	timer_fall = new QTimer(this);
	timer_fall->setInterval(15);
	connect(timer_fall, &QTimer::timeout, bejeweled, &Bejeweled::current_Time_fall);

	timer_elimi = new QTimer(this);
	timer_elimi->setInterval(10);
	connect(timer_elimi, &QTimer::timeout, bejeweled, &Bejeweled::current_Time_elimi);


	mediaPlayer_eliminate = new QMediaPlayer(bejeweled);//设置背景音乐
	mediaPlayer_eliminate->setMedia(QUrl::fromLocalFile("music//eliminate.wav"));//设置音乐的资源文件
	mediaPlayer_eliminate->setVolume(bejeweled->getGameMusic());//音量

	mediaPlayer_swap = new QMediaPlayer(bejeweled);//设置背景音乐
	mediaPlayer_swap->setMedia(QUrl::fromLocalFile("music//swap.wav"));//设置音乐的资源文件
	mediaPlayer_swap->setVolume(bejeweled->getGameMusic());//音量


	mediaPlayer_fall = new QMediaPlayer(bejeweled);//设置背景音乐
	mediaPlayer_fall->setMedia(QUrl::fromLocalFile("music//fall.wav"));//设置音乐的资源文件
	mediaPlayer_fall->setVolume(bejeweled->getGameMusic());//音量

	mediaPlayer_collision = new QMediaPlayer(bejeweled);//设置背景音乐
	mediaPlayer_collision->setMedia(QUrl::fromLocalFile("music//collision.wav"));//设置音乐的资源文件
	mediaPlayer_collision->setVolume(bejeweled->getGameMusic());//音量
}

LimitTimeMode::~LimitTimeMode()
{}

void LimitTimeMode::swap(Jewel& a, Jewel& b)	//交换宝石
{
	situation = SWAP;
	mediaPlayer_swap->stop();
	mediaPlayer_swap->play();
	movePoint.clear();
	movePoint.emplace_back(make_pair(QPoint(a.x(), a.y()), QPoint(b.x(), b.y())), 0);
	movePoint.emplace_back(make_pair(QPoint(b.x(), b.y()), QPoint(a.x(), a.y())), 0);
	timer_swap->start();
}

void LimitTimeMode::eliminate()		//消除宝石,可消除返回是，不可消除返回非
{
	situation = ELIMINATE;
	mediaPlayer_eliminate->stop();
	mediaPlayer_eliminate->play();
	timer_elimi->start();
}

bool LimitTimeMode::iseliminable()
{
	elimi.clear();
	int eliminate_x = 0;
	int eliminate_y = 0;
	int eliminate_type = -1;
	int whether_eliminate = 0;
	for (int x = 0; x < rows; x++) {		//淘汰横向满足条件的宝石

		int eliminate_x_length = 1;		//每一次遍历一排先将消除长度设置为不可选
		eliminate_type = -1;	//每一次遍历一列先将消除类型设置为空
		for (int y = 0; y < cols; y++) {
			if (frame[x][y]->type() == eliminate_type) {	//连续颜色
				eliminate_x_length++;	//横向消除长度自增
			}
			else {	//连续颜色中断			
				if (eliminate_x_length >= 3 && eliminate_type != EMPTY) {	//可以消除
					for (int i = 0; i < eliminate_x_length; i++) {
						//frame[x][eliminate_y + i]->settype(EMPTY);
						//-----------------------------------------------------------------
						if (rocket_x == x && rocket_y == eliminate_y + i) {//纵向淘汰火箭横向消
							for (int i = 0; i < rows; i++) {
								if (i != rocket_x)
									elimi.emplace_back(i,rocket_y);
							}
						}
						//------------------------------------------------------------------
						elimi.emplace_back(x, eliminate_y + i);
					}
					whether_eliminate = 1;		//状态为可以消除
				}
				eliminate_y = y;
				eliminate_x_length = 1;
				eliminate_type = frame[x][y]->type();
			}
		}
		if (eliminate_x_length >= 3 && eliminate_type != EMPTY) {
			whether_eliminate = 1;		//状态为可以消除
			for (int i = 1; i <= eliminate_x_length; i++) {
				//frame[x][cols - i]->settype(EMPTY);
				//-----------------------------------------------------------------
				if (rocket_x == x && rocket_y == cols - i) {//横向淘汰火箭纵向消
					for (int i = 0; i < rows; i++) {
						if (i != rocket_x)
							elimi.emplace_back(i, rocket_y);
					}
				}
				//------------------------------------------------------------------
				elimi.emplace_back(x, cols - i);

			}
		}
	}
	for (int y = 0; y < cols; y++) {	//淘汰纵向满足条件的宝石
		int eliminate_y_length = 1;	  //每一次遍历一列先将消除长度设置为1
		eliminate_type = -1;	//每一次遍历一列先将消除类型设置为空
		for (int x = 0; x < cols; x++) {
			if (frame[x][y]->type() == eliminate_type) {	//连续颜色
				eliminate_y_length++;	//纵向消除长度自增
			}
			else {	//连续颜色中断
				if (eliminate_y_length >= 3 && eliminate_type != EMPTY) {		//可以消除
					whether_eliminate = 1;		//状态为可以消除
					for (int i = 0; i < eliminate_y_length; i++) {
						//frame[eliminate_x + i][y]->settype(EMPTY);
						//-----------------------------------------------------------------
						if (rocket_x == eliminate_x + i && rocket_y == y) {//纵向淘汰火箭横向消
							for (int i = 0; i < cols; i++) {
								if(i!=rocket_y)
									elimi.emplace_back(rocket_x, i);
							}		
						}
						//------------------------------------------------------------------
						elimi.emplace_back(eliminate_x + i, y);
					}
				}
				eliminate_type = frame[x][y]->type();
				eliminate_x = x;
				eliminate_y_length = 1;
			}
		}
		if (eliminate_y_length >= 3 && eliminate_type != EMPTY) {
			whether_eliminate = 1;		//状态为可以消除
			for (int i = 1; i <= eliminate_y_length; i++) {
				//frame[rows - i][y]->settype(EMPTY);
				//-----------------------------------------------------------------
				if (rocket_x == rows-i && rocket_y == y) {//纵向淘汰火箭横向消
					for (int i = 0; i < cols; i++) {
						if (i != rocket_y)
							elimi.emplace_back(rocket_x, i);
					}
				}
				//------------------------------------------------------------------
				elimi.emplace_back(rows - i, y);
			}
		}
	}
	return whether_eliminate;
}

void LimitTimeMode::fill()		//填充宝石(包含宝石下落以及新的宝石添加)
{
	situation = FALL;
	movePoint.clear();	//先清除下落点集合
	for (int y = 0; y < cols; y++) {
		int destnation = rows - 1;
		for (int x = rows - 1; x  >=0 ; x--) {		//从上到下遍历每一列宝石
			if (frame[x][y]->type() != EMPTY) {
				movePoint.emplace_back(make_pair(make_pair(QPoint(x, y), QPoint(destnation-- , y)),0));
			}
		}
		if (destnation != rows - 1) {
			destnation++;
			for (int i = 0; i < destnation; i++) {
				frameAbove[rows - destnation + i][y]->setx(i - destnation);
				// 使用随机设备作为种子
				std::random_device rd;

				// 使用 Mersenne Twister 引擎和分布
				std::mt19937 gen(rd());
				std::uniform_int_distribution<int> distribution(RED, GOLDEN);
				frameAbove[rows - destnation + i][y]->settype(distribution(gen));
				movePoint.emplace_back(make_pair(make_pair(QPoint(i - destnation, y), QPoint(i, y)), 0));
			}
		}	
	}
	for (auto it = movePoint.begin(); it != movePoint.end();) {
		if (it->first.first == it->first.second) {
			// 删除满足条件的元素，并将迭代器递增到下一个位置
			it = movePoint.erase(it);
		}
		else {
			++it;
		}
	}

	if (!movePoint.empty()) {
		situation = FALL;
		timer_fall->start();
	}
	else {
		situation = UNSELECTED;
	}
}

void LimitTimeMode::Refresh()		//刷新宝石
{

}

bool LimitTimeMode::Hint() {
	bool flag = 0; // 标志判断能不能有可以实现消除功能的交换
	//当前界面已经没有可消除的宝石
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (i < 7) {  //向下交换进行判断
				int type = frame[i][j]->type();
				frame[i][j]->settype(frame[i + 1][j]->type());
				frame[i + 1][j]->settype(type);
				if (iseliminable()) {
					frame[i + 1][j]->settype(frame[i][j]->type());
					frame[i][j]->settype(type);
					flag = 1;
					cout << "(" << i << "," << j << ")" << "     " << "(" << i + 1 << "," << j << ")" << endl;
					//高亮
					//break;
				}
				else{
					frame[i + 1][j]->settype(frame[i][j]->type());
					frame[i][j]->settype(type);
				}
			}
			if (j < 7) {  //向右交换进行判断
				int type = frame[i][j]->type();
				frame[i][j]->settype(frame[i][j + 1]->type());
				frame[i][j + 1]->settype(type);
				if (iseliminable()) {
					frame[i][j + 1]->settype(frame[i][j]->type());
					frame[i][j]->settype(type);
					flag = 1;
					cout << "(" << i << "," << j << ")" << "     " << "(" << i << "," << j + 1 << ")" << endl;

					//高亮
					//break;
				}
				else{
					frame[i][j + 1]->settype(frame[i][j]->type());
					frame[i][j]->settype(type);
				}
			}
		}
	}
	return flag;
}

