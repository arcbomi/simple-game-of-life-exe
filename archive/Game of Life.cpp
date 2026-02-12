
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




std::string getConfig(const char* configFile,const char* vName);

bool fileConfig();

void getMouseCoor();

void HideCursor();

void fillrectangle();

void drawRect(int x,int y,int flag);

void randMap();

void readMap();

void CreateMap();

void fillrectangle();

void Print(int thisMap[M][N],int lastMap[M][N]);

void InitShowMap(int thisMap[M][N]);

void Run();
void Calculate(int nowMap[M][N],int lastMap[M][N]);
void RenewMap();
void Pos(int x, int y);


int main(int argc,char**argv)
{
	ShowWindow(wind.cmdhWnd,HIDE_WINDOW);
	initgraph(1,1);
	closegraph();
	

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
			
			if (msg.is_left() && msg.is_down())
				flag = true;
		}
		
		if(true)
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
	if(_access(".conf",0)!=-1)
	{
		if(_access(".conf",04)!=-1)
			{
				
				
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
			
			count = 0;
			
			
			if(0 == i)
			{
				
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
				
				count = nowMap[i-1][j]+nowMap[i-1][j+1]+nowMap[i][j+1]+nowMap[i+1][j+1]+nowMap[i+1][j];
			else if(N-1 == j)
				count = nowMap[i-1][j]+nowMap[i-1][j-1]+nowMap[i][j-1]+nowMap[i+1][j-1]+nowMap[i+1][j];
			else
				count = nowMap[i-1][j]+nowMap[i-1][j-1]+nowMap[i][j-1]+nowMap[i+1][j-1]+nowMap[i+1][j]+nowMap[i-1][j+1]+nowMap[i][j+1]+nowMap[i+1][j+1];
			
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
		
		ShowWindow(wind.cmdhWnd,SW_NORMAL);
		GetWindowRect(wind.cmdhWnd, &wind.cmdPos);
		SetWindowPos(wind.cmdhWnd,NULL,wind.cmdPos.left,wind.cmdPos.top,config.cmdCoorx,config.cmdCoory,NULL);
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
		
		initgraph(N*config.space,M*config.space);
		setcaption(config.caption.c_str());
		CreateMap();
		InitShowMap(map);
		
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
	
	
	setcolor(0x686868);
	if(flag)
	{
		setfillcolor(WHITE);
	}
	else
	{
		setfillcolor(BLACK);
	}
	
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
			
			if(thisMap[i][j] != lastMap[i][j])
			{
				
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
	
}
void Pos(int x, int y)
{
	COORD pos;
	HANDLE hOutput;
	pos.X = x;
	pos.Y = y;
	hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	SetConsoleCursorPosition(hOutput, pos);
}
