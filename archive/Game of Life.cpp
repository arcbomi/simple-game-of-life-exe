//#define SHOW_CONSOLE	
#include <stdio.h>
#include <iostream>
#include <string>
#include <windows.h>
#include <graphics.h>
#include <string>
#include <fstream>
#include <sstream>
#include <io.h>
#include <algorithm>
#include<thread>

#define M 100
#define N 100
//全局变量区
int map[M][N] = {0};
int Map2[M][N] = {0};
int thisFlag = 1;

struct game
{
	bool gameMode=0;
	bool guiMode=0;
	bool lattice=1;
	bool render=0;
	int sleep=10;	
	int space=10;
	int cmdCoorx=1000;
	int cmdCoory=700;
	std::string caption;
	bool createMap=0;
	
}config;

struct gameWindow
{
HWND cmdhWnd=GetConsoleWindow();
RECT cmdPos;
HWND egehWnd;
	
}wind;


//函数声明区
//获取配置文件指定信息
std::string getConfig(const char* configFile,const char* vName);
//获取配置信息1-正常 0-错误
bool fileConfig();
//获取鼠标
void getMouseCoor();
//隐藏光标
void HideCursor();
//画填充矩形
void fillrectangle();
//绘制正方形
void drawRect(int x,int y,int flag);
//随机地图
void randMap();
//读取地图
void readMap();
//随机创建初始地图
void CreateMap();
//画填充矩形
void fillrectangle();
//打印当前的地图
void Print(int thisMap[M][N],int lastMap[M][N]);
//初始化打印地图
void InitShowMap(int thisMap[M][N]);
//保持运行的函数
void Run();
void Calculate(int nowMap[M][N],int lastMap[M][N]);//把RenewMap传过来的地图根据规则计算新的地图
void RenewMap();//根据地图编号，调用计算函数，传入当前的地图，并更新当前的地图编号
void Pos(int x, int y);//设置光标位置，决定要在什么位置输出


int main(int argc,char**argv)
{
	ShowWindow(wind.cmdhWnd,HIDE_WINDOW);
	initgraph(1,1);
	closegraph();
	//i dunno ?

	for(int i=0;i<argc;i++)
	{
		if(strcmp(argv[i],"-r")==0)
		{
			config.gameMode=0;
		}
		else if(strcmp(argv[i],"-d")==0)
		{
			config.gameMode=1;	
		}		
		else if(strcmp(argv[i],"-c")==0)
		{
			config.guiMode=0;
		}
		else if(strcmp(argv[i],"-g")==0)
		{
			config.guiMode=1;
		}

	}
	if(fileConfig())
	{
		Run();	
	}
	else
	{
		MessageBox(0,"[Error]: config file", "Error 0x1", MB_OK);
	}
	return 0;
}

std::string getConfig(const char* configFile,const char* vName)
{
	// std::ifstream is RAII, i.e. no need to call close
    std::ifstream cFile(configFile);
    if (cFile.is_open())
    {
        std::string line;
        while (getline(cFile, line)) 
        {
            line.erase(std::remove_if(line.begin(), line.end(), isspace),line.end());
            if (line[0] == '#' || line.empty()) continue;

            auto delimiterPos = line.find("=");
            auto name = line.substr(0, delimiterPos);
            auto value = line.substr(delimiterPos + 1);

            //Custom coding
            if (name == vName) 
			{
				return value;
			}
        }
    }
    else 
    {
    	MessageBox(0,"[Error]: config file", "Error 0x2", MB_OK);
    }
    return "";
}

void getMouseCoor()
{
	int x,y;
	bool flag;
	for (; is_run(); delay_fps(60))
	{
		mouse_msg msg = { 0 };
		x=msg.x/config.space;
		y=msg.y/config.space;
		flag = false;
		while (mousemsg()) 
		{
			msg = getmouse();
			//对消息进行检测，只进行简单操作
			if (msg.is_left() && msg.is_down())
				flag = true;
		}
		
		if(true)//鼠标左键
		{
			if(y=N-1 and x== M-1)
			{
				return;
			}
			map[y][x]=1;
		}
		else
		{
			map[y][x]=0;
		}
	}
}

bool fileConfig()
{
	if(_access(".conf",0)!=-1)//文件是否存在
	{
		if(_access(".conf",04)!=-1)//文件读取权限
			{
				//https://stackoverflow.com/questions/2165921/converting-from-a-stdstring-to-bool/15646083
				//istringstream to bool
				std::istringstream(getConfig(".conf","lattice")) >>config.lattice;
				std::istringstream(getConfig(".conf","render"))>>config.render;
				config.sleep=stoi(getConfig(".conf","sleep"));		
				config.space=stoi(getConfig(".conf","space"));
				config.cmdCoorx=stoi(getConfig(".conf","cmdCoorx"));
				config.cmdCoory=stoi(getConfig(".conf","cmdCoory"));
				config.caption=getConfig(".conf","caption");
				std::istringstream(getConfig(".conf","createMap"))>>config.createMap;
			}
			else
			{
				return false;	
			}
	}
	else
	{
		return false;	
	}
	
	
	return true;
}

void HideCursor() 
{ CONSOLE_CURSOR_INFO cursor_info = {1, 0};
 SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor_info); 
}
void RenewMap()
{
	//遍历当前的地图数组,依次计算每个格子的后一个状态，并更新新的地图
	if(1 == thisFlag)
	{
		Calculate(map,Map2);
		thisFlag = 2;
	}
	else
	{
		Calculate(Map2,map);
		thisFlag = 1;
	}	
}
void Calculate(int nowMap[M][N],int lastMap[M][N])
{
	int i = 0,j = 0,count = 0;
	for(i = 0;i < M;i++)
	{
		for(j = 0;j < N;j++)
		{
			//因为活细胞是1，所以直接将自己周围对应的地图数字相加就是活细胞个数
			count = 0;
			//列举出几种边界情况，特殊计算，否则计算四周
			//第一排   最后一排  左边中间  右边中间  正中间
			if(0 == i)
			{
				//在第一排
				if(0 == j)
				{
					count = nowMap[i][j+1]+nowMap[i+1][j]+nowMap[i+1][j+1];
				}
				else if(j == N-1)
				{
					count = nowMap[i][j-1]+nowMap[i+1][j]+nowMap[i+1][j-1];
				}
				else
				{
					count = nowMap[i][j-1]+nowMap[i+1][j-1]+nowMap[i][j+1]+nowMap[i+1][j]+nowMap[i+1][j+1];
				}
			}
			else if(M-1 == i)
			{
				if(0 == j)
				{
					count = nowMap[i][j+1]+nowMap[i-1][j]+nowMap[i-1][j+1];
				}
				else if(j == N-1)
				{
					count = nowMap[i][j-1]+nowMap[i-1][j]+nowMap[i-1][j-1];
				}
				else
				{
					count = nowMap[i][j-1]+nowMap[i-1][j-1]+nowMap[i][j+1]+nowMap[i-1][j]+nowMap[i-1][j+1];
				}
			}
			else if(0 == j)
				//要注意，前面已经计算过的不用在考虑，所以这个时候，肯定是靠左边中间的
				count = nowMap[i-1][j]+nowMap[i-1][j+1]+nowMap[i][j+1]+nowMap[i+1][j+1]+nowMap[i+1][j];
			else if(N-1 == j)
				count = nowMap[i-1][j]+nowMap[i-1][j-1]+nowMap[i][j-1]+nowMap[i+1][j-1]+nowMap[i+1][j];
			else
				count = nowMap[i-1][j]+nowMap[i-1][j-1]+nowMap[i][j-1]+nowMap[i+1][j-1]+nowMap[i+1][j]+nowMap[i-1][j+1]+nowMap[i][j+1]+nowMap[i+1][j+1];
			//根据count的结果来判断新的地图中细胞的生死
			if(3 == count)
				lastMap[i][j] = 1;
			else if(2 == count)
				lastMap[i][j] = nowMap[i][j];
			else
				lastMap[i][j] = 0;
		}
	}
}

void Run()
{
	api_sleep(500);
	config.guiMode=1;
	int i = 0,j = 0;
	
	if(config.guiMode==0)
	{
		system("cls");
		//设置cmd的大小
		ShowWindow(wind.cmdhWnd,SW_NORMAL);
		GetWindowRect(wind.cmdhWnd, &wind.cmdPos);//获取cmd的坐标
		SetWindowPos(wind.cmdhWnd,NULL,wind.cmdPos.left,wind.cmdPos.top,config.cmdCoorx,config.cmdCoory,NULL);//移动cmd	
		CreateMap();
		InitShowMap(map);
		while(1)
		{
			RenewMap();
			api_sleep(config.sleep);
			if(1 == thisFlag)
				Print(Map2,map);
			else
				Print(map,Map2);
		}
	}
	else
	{
		//ShowWindow(wind.cmdhWnd,HIDE_WINDOW);
		initgraph(N*config.space,M*config.space);
		setcaption(config.caption.c_str());
		CreateMap();
		InitShowMap(map);
		//std::thread th2(getMouseCoor);
		for (; is_run(); delay_fps(60)) 
		{
			RenewMap();
			delay_ms(0+config.sleep);
			if(1 == thisFlag)
				Print(Map2,map);
			else
				Print(map,Map2);
				
		}
			
	}
	
}

void fillrectangle(int x1,int x2,int x3,int x4)
{
	if(config.lattice)
	{
		rectangle(x1,x2,x3,x4);
	}
	
	bar(x1+1,x2+1,x3-1,x4-1);
}

void drawRect(int x,int y,int flag)
{
	//设置格子颜色
	//灰色 0x686868
	setcolor(0x686868);
	if(flag)
	{
		setfillcolor(WHITE);
	}
	else
	{
		setfillcolor(BLACK);
	}
	//画方块
	fillrectangle(x*config.space,y*config.space,
					x*config.space+config.space,y*config.space+config.space);	
}

void CreateMap()
{
	randomize();
	int i = 0,j = 0;
	for(i = 0;i < M;i++)
	{
		for(j = 0;j < N;j++)
		{
				map[i][j]=random(2);
				Map2[i][j]=map[i][j];
		}
	}
}
void Print(int thisMap[M][N],int lastMap[M][N])
{
	int i = 0,j = 0;
	for(i = 0;i < M;i++)
	{
		for(j = 0;j < N;j++)
		{
			//不相等，所以需要改变输出
			if(thisMap[i][j] != lastMap[i][j])
			{//这里的符号需要占两个字符
				
				if(0 == lastMap[i][j])
					if(config.guiMode==0)
					{
						Pos(2*j,i);
						printf("□");
					}
					else
					{
						drawRect(j,i,0);
					}
				else
					if(config.guiMode==0)
					{
						Pos(2*j,i);
						printf("■");
					}
					else
					{
						drawRect(j,i,1);
					}
			}
		}
	}
	//Pos(N,M);
}
void InitShowMap(int thisMap[M][N])
{
	int i = 0,j = 0;
	for(i = 0;i < M;i++)
	{
		for(j = 0;j < N;j++)
		{
			if(0 == thisMap[i][j])
				if(config.guiMode==0)
				{
					printf("□");
				}
				else
				{
					drawRect(j,i,0);
				}
			
			else
			if(config.guiMode==0)
			{
				printf("■");
			}
			else
			{
				drawRect(j,i,1);
			}
				
		}
		if(config.guiMode==0)
		{
			printf("\n");
		}
		
	}
	//printf("请按Y(y)继续进化：");
}
void Pos(int x, int y)//设置光标位置
{//要注意这里的x和y与 数组的x和y是反的
	COORD pos;
	HANDLE hOutput;
	pos.X = x;
	pos.Y = y;
	hOutput = GetStdHandle(STD_OUTPUT_HANDLE);//返回标准的输入、输出或错误的设备的句柄，也就是获得输入、输出/错误的屏幕缓冲区的句柄
	SetConsoleCursorPosition(hOutput, pos);
}