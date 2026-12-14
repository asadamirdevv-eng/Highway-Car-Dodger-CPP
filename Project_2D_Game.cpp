#include<iostream>
#include<windows.h>
#include<conio.h>
using namespace std;
void gotoxy(int x,int y);
void printMaze();
void displayCar(int x,int y);
void carMove(int x,int y);
void eraseCar(int x,int y);
void drawLaneLine(int height,int offset);
void hideCursor();
void drawObstacle(int ox,int oy);
void eraseObstacle(int ox,int oy);
int main()
{
    system("cls");
    hideCursor();
    printMaze();
    int laneOffset=0;
    bool gameover=false;
    drawLaneLine(22,laneOffset);
    int x=10,y=15;
    int obsX=33,obsY=1;
    int laneTick=0;
    int obsTick=0;
    int obs2X=33,obs2Y=-6;
    int score=0;
    system("cls");
gotoxy(15, 7);  cout << "========================================";
gotoxy(15, 8);  cout << "          HIGHWAY CAR DODGER            ";
gotoxy(15, 9);  cout << "========================================";
gotoxy(15, 11); cout << "        Get Ready... Starting in:       ";
Sleep(800);

gotoxy(34, 13); cout << "  3  ";
Sleep(800);

gotoxy(34, 13); cout << "  2  ";
Sleep(800);

gotoxy(34, 13); cout << "  1  ";
Sleep(800);

gotoxy(32, 13); cout << " START! ";
Sleep(600);

system("cls");
printMaze();
    while(!gameover)
    {
       if(_kbhit())//key dubane per hi move ho khud se x=x+1 na ho
       {
        char ch=_getch(); // dabi hui key ka code parhne ke liye 
        if(ch==-32 || ch==0)
        {
            char arrow=_getch(); // actual arrow key parhne ke liye 
            eraseCar(x,y); // new jagah pe ajne ke liye purani car mitna zaruri hai 
            if(arrow==75 && x>4) //left key(75)dabane per left move  
            x-=2;
            else if(arrow==77 && x<53) // right key 77 dubane per right move 
            x+=2;
        }
        else 
        {
            eraseCar(x,y);
            if((ch=='a'||ch=='A')&& x>3)
            x-=2;
            else if((ch=='d'||ch=='D')&&x<52)
            x+=2;
        }
      }
      gotoxy(60,5);
      cout<<"Score: "<< score << " ";
      laneTick++;
      if(laneTick%4==0)
      {
          laneOffset=(laneOffset+1)%2; //her frame per 0 or 1 ke darmiyan badalta hai takee road chalti lage
      } 
    drawLaneLine(22,laneOffset);
    displayCar(x,y);
    drawObstacle(obsX,obsY);
    drawObstacle(obs2X,obs2Y);
    if((abs(x-obsX)<=2 && abs(y-obsY)<=1)||(abs(x-obs2X)<=2 && abs(y-obs2Y)<=1))
    //collision check
    {
        gameover=true;
        break;
    }
    Sleep(55);
    obsTick++;
    if(obsTick % 2==0)
    {
      eraseObstacle(obsX,obsY);
      eraseObstacle(obs2X,obs2Y);
      obsY=obsY+1;
      obs2Y=obs2Y+1;
    }
    if(obsY>=21)
    {
        score++;
        obsY=2;
        int lane=rand()%3;
        if (lane==0)obsX=12;//left lane
        else if(lane==1) obsX=33; //centre lane
        else obsX=50; // right lane
    }
    if(obs2Y>=21)
    {
        score++;
        obs2Y=2;
        int lane2=rand()%3;
        if(lane2==0)obs2X=12;
        else if(lane2==1)obs2X=33;
        else obs2X=50;
    }
    eraseCar(x,y);
    }
    system("cls");
gotoxy(15, 7);  cout << "========================================";
gotoxy(15, 8);  cout << "              GAME OVER !               ";
gotoxy(15, 9);  cout << "========================================";
gotoxy(15, 11); cout << "   Final Score : " << score;
gotoxy(15, 12); cout << "   Status      : " << (score >= 10 ? "Pro Driver!" : "Nice Try!");
gotoxy(15, 14); cout << "========================================";
gotoxy(15, 16);
 return 0;    
}
void gotoxy(int x,int y)
{  
    COORD coordinates;
    coordinates.X=x;
    coordinates.Y=y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),coordinates);
}
void printMaze()
{
 cout<<"|%|-------------------------------------------------------------------|%|"<<endl;
 for(int i=0;i<22;i++)
 {
 cout<<"|%|                                                                   |%|"<<endl;
 }
 cout<<"|%|-------------------------------------------------------------------|%|"<<endl;
 }
void drawLaneLine(int height,int offset)
{
    for(int y=1;y<=height;y++)
    {
        if((y+offset)%2==0)
        {
            gotoxy(24,y);
            cout<<"|";

            gotoxy(46,y);
            cout<<"|";
        }
        else
        {
            gotoxy(24,y);
            cout<<" ";
            gotoxy(46,y);
            cout<<" ";
        }
    }
}
void displayCar(int x,int y)
{
    gotoxy(x,y);
    cout<<" _|_ ";
    gotoxy(x,y+1);
    cout<<"[___]";
    gotoxy(x,y+2);
    cout<<"o---o";
}
void eraseCar(int x,int y)
{
    gotoxy(x,y);
    cout<<"     ";
    gotoxy(x,y+1);
    cout<<"     ";
    gotoxy(x,y+2);
    cout<<"     ";
}
void carMove(int x,int y)
{
    displayCar(x,y);
    Sleep(200);
    eraseCar(x,y);
    drawLaneLine(22,0);
}
void hideCursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(consoleHandle, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &cursorInfo);
}
void drawObstacle(int ox,int oy)
{
    gotoxy(ox,oy);
    cout<<"###";
}
void eraseObstacle(int ox,int oy)
{
    gotoxy(ox,oy);
    cout<<"   "; // 3 spaces cuz obstacles 3 characters ki
}
