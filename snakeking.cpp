#include<iostream>
#include<conio.h>
#include<Windows.h>
using namespace std;


enum Direction {STOP =0,LEFT,RIGHT,UP,DOWN};
Direction dir;
bool gameOver;
const int height=20;
const int width=20;

int headX,headY,fruitX,fruitY,score;
int tail_len;
int tailX[100],tailY[100];

void setup();
void draw();
void input();
void logic();


int main()
{
    char start;
    cout<<"\t__________________________________\n";
    cout<<"\t\t"<<"SNAKE KING\n";
    cout<<"\t__________________________________\n";
    cout<<"      PRESS 's' TO START\n";
    cin>>start;
    if(start=='s')
    
    {
        //cout<<"GAME STARTED";
        setup();
        while(!gameOver)
        {
            draw();
            input();
            logic();
            Sleep(50);
            system("cls");
          
        }

    }
    
}
void setup()
{
         gameOver=false;
         dir=STOP;
         headX=width/2;
         headY=height/2;
         fruitX=rand()%width;
         fruitY=rand()%height;
         score=0;
}
void draw()
{
     system("cls");
     //UPPER BORDER
     cout<<"\t\t";
     for(int i=0;i<width-8;i++)
     {
        cout<<"||";
     }
     cout<<endl;

     //SNAKE ,FRUIT ,SPACE,SIDE BORDERS 
     for(int i=0;i<height;i++)
     {
        for(int j=0;j<width;j++)
        {
               if(j==0)
               {
                   cout<<"\t\t|| ";
               }
               if(i==headY &&j==headX)
               {
                cout<<"O";
               }
               else if(i==fruitY &&j==fruitX)
               {
                  cout<<"*";
               }
               else
               {
                bool print=false;
                 for(int k=0;k<tail_len;k++)
                 {
                    if(tailX[k]==j&&tailY[k]==i)
                    {
                        cout<<"o";
                        print=true;
                    }
                 }
                 if(!print)
                 {
                    cout<<" ";
                 }
               }
               if(j==width-1)
               {
                cout<<"||";
               }
            }
        cout<<endl;
    }   
    cout<<"\t\t";
        for(int i=0;i<width-8;i++)
     {
        cout<<"||";
     }
        
        cout<<endl;
        cout<<"\t\t\t\tSCORE :"<<score<<endl;
     
}

void input()
{
    if(_kbhit())
    switch(getch())
    {
        case 'a':
             dir=LEFT;
             break;
         case 'd':
             dir=RIGHT;
             break;
        case 'w':
             dir=UP;
             break;
        case 'x':
             dir=DOWN;
             break;
             default:
                 break;
    }
}
void logic()
{
      int prevX=tailX[0];
      int prevY=tailY[0];
      int prev2X,prev2Y;
      tailX[0]=headX;
      tailY[0]=headY;
      for(int i=1;i<tail_len;i++)
      {
        prev2X=tailX[i];
        prev2Y=tailY[i];
        tailX[i]=prevX;
        tailY[i]=prevY;
        prevX=prev2X;
        prevY=prev2Y;
      }

      switch(dir)
      {
        case LEFT:
           headX--;
           break;
        case RIGHT:
            headX++;
            break;
        case UP:
            headY--;
            break;
        case DOWN:
             headY++;
             break;

        default:
            break;
      }

      //touch walls
      if(headX>=width)
      {
        headX=0;
      }
      else if(headX<0)
      {
        headX=width-1;
      }
      if(headY>=height)
      {
        headY=0;
      }
      else if(headY<0)
      {
        headY=height-1;
      }

      for(int i=0;i<tail_len;i++)
      {
        if(tailX[i]==headX && tailY[i]==headY)
        {
            gameOver=true;
        }
      }

      //Eat fruit
      if(headX==fruitX &&headY==fruitY)
      {
      score+=10;
      fruitX=rand()%width;
      fruitY=rand()%height;
      tail_len++;

}}