#include<iostream>
#include <cstdlib>
#include<time.h>
#include<conio.h>
#include <windows.h>

using namespace std;

// to make the terminal more stable while the draw function is being instantly called
void gotoxy(int x, int y){
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// enum---> contains the direction of the ball
enum edir {stop=0,Left=1,upleft=2,downleft=3,Right=4,upright=5,downright=6};

class cBall{
    int x,y; // the initial ball position
    int originalx,originaly; // the original ball position
    edir direction; // the direction container

    public:
    // constructor to initiate everything
    cBall(int posx, int posy){
        originalx=posx;
        originaly=posy;
        x=posx;
        y=posy;
        direction=stop;
    }
    // if any player scores a point ----> reset function reset everything except the score
    void reset(){
        x=originalx;
        y=originaly;
        direction=stop;
    }
    // to change the direction of the ball
    void change(edir d){
        direction=d;
    }
    // the ball direction must be random
    void randomDirection(){
        direction=(edir)((rand()%6)+1);
    }

    inline int getX(){
        return x;
    }
    inline int getY(){
        return y;
    }
    inline edir getdir(){
        return direction;
    }

    void move() {
    switch (direction)
    {
        case stop: break;
        case Left: x--; break;
        case Right: x++; break;
        case upleft: y--; x--; break;
        case downright: y++; x++; break;
        case downleft: y++; x--; break;
        case upright: y--; x++; break;
        default: break;
    }
    }
    // to print these functions in the terminal 
    friend ostream & operator << (ostream & o, cBall c){
        o<<"Ball ["<<c.x<<","<<c.y<<"]["<<c.direction<<"]";
        return o;
    }



};
// class for player
class cpadal{
    int x,y;
    int originalx,originaly;
    public:
    cpadal(){
        x=0;
        y=0;
    }
    cpadal(int posx, int posy) : cpadal(){
        originalx=posx;
        originaly=posy;
        x=posx;
        y=posy;
    }
    inline void reset(){
        x=originalx;
        y=originaly;
    }
    inline int getX(){
        return x;
    }
    inline int getY(){
        return y;
    }
    inline void moveup(){
        y--;
    }
    inline void movedown(){
        y++;
    }
    friend ostream & operator << (ostream & o, cpadal c){
        o<<"padal ["<<c.x<<","<<c.y<<"]";
        return o;
    }
};
// the main game manager
class cgame{
    int width,height;
    int score1,score2;
    char u1,d1,u2,d2;
    bool quit;
    cBall * ball;
    cpadal *player1;
    cpadal *player2;

    public:
        cgame(int w, int h){
            srand(time(NULL)); // no time gap
            quit=false; // formerly the game will be on
            // keyboard keys to control the game
            u1='w';
            u2='i';
            d1='s';
            d2='k';
            score1=score2=0;
            width=w;
            height=h;
            ball=new cBall(w/2,h/2);
            player1=new cpadal(1,h/2-3); // the padal will be 4 strokes
            player2=new cpadal(w-2,h/2 -3); // the padal will be 4 strokes
        }
        // to free the memory 
        ~cgame(){
            delete ball;
            delete player1;
            delete player2;
        }
        // to increase the score 
        void scoreup(cpadal* player){
            if(player == player1){
                score1++;
            }
            else if(player==player2){
                score2++;
            }
            
            // if anyone scores --->the terminal will be reset to the initial position keeping a track of scores
            ball->reset();
            player1->reset();
            player2->reset();
        }
        // to display everything
        void draw(){
            gotoxy(0,0);
            // top wall
            for(int i=0;i<width+2;i++){
                cout<<"\xB2";
            }
            cout<<endl;
            // the main part and side walls
            for(int j=0;j<height;j++){
                for(int i=0;i<width;i++){
                    int ballx=ball->getX();
                    int bally=ball->getY();
                    int p1x=player1->getX();
                    int p2x=player2->getX();
                    int p1y=player1->getY();
                    int p2y=player2->getY();

                    // to build the left wall
                    if(i==0){
                        cout<<"\xB2";
                    }
                    // determine the main game display part

                    // display the ball
                    if(ballx==i && bally==j){
                        cout<<"o";
                    }

                    // player 1
                    else if(p1x==i && p1y==j){
                        cout<<"\xDB";
                    }
                    else if(p1x==i && p1y+1==j){
                        cout<<"\xDB";
                    }
                    else if(p1x==i && p1y+2==j){
                        cout<<"\xDB";
                    }
                    else if(p1x==i && p1y+3==j){
                        cout<<"\xDB";
                    }

                    // player 2
                    else if(p2x==i && p2y==j){
                        cout<<"\xDB";
                    }
                    else if(p2x==i && p2y+1==j){
                        cout<<"\xDB";
                    }
                    else if(p2x==i && p2y+2==j){
                        cout<<"\xDB";
                    }
                    else if(p2x==i && p2y+3==j){
                        cout<<"\xDB";
                    }

                    // to display the rest game field
                    else{
                        cout<<" ";
                    }
                    
                    // to build the right wall
                    if(i== width-1){
                        cout<<"\xB2";
                    }

                }
                cout<<endl;
            }

            // the bottom wall
            for(int i=0;i<width+2;i++){
                cout<<"\xB2";
            }
            cout<<endl;
            cout<<"score 1 :"<<score1<<endl<<"score 2 :"<<score2<<endl;
            
        }
        void input(){
            ball->move();
                    int ballx=ball->getX();
                    int bally=ball->getY();
                    int p1x=player1->getX();
                    int p2x=player2->getX();
                    int p1y=player1->getY();
                    int p2y=player2->getY();
                    if(_kbhit()){

                        // input from the keyboard
                        char curr=_getch();

                        // for the players
                        if(curr==u1){
                            if(p1y >0) player1->moveup();
                        }
                        if(curr==u2){
                            if(p2y >0) player2->moveup();
                        }
                        if(curr==d1){
                            if(p1y +4 < height) player1->movedown();
                        }
                        if(curr==d2){
                            if(p2y +4 < height) player2->movedown();
                        }

                        // if the game is over -----> it will restart with new ball position
                        if(ball->getdir()==stop){
                            ball->randomDirection();
                        }

                        // if 'q' id pressed ---> the game is terminated
                        if(curr=='q'){
                            quit=true;
                        }
                    }

        }
        void logic(){
                    int ballx=ball->getX();
                    int bally=ball->getY();
                    int p1x=player1->getX();
                    int p2x=player2->getX();
                    int p1y=player1->getY();
                    int p2y=player2->getY();

                    // collision between the player 1 and the ball
                    for(int i=0;i<4;i++){

                        // if the ball touches the the of the player 1
                        if(ballx ==p1x+1){

                            // if the ball definitely touches the player 1
                            if(bally==p1y+i){
                                // ball touches the left padal ,, direction to go==> right, upright, downright
                                ball->change((edir)((rand()%3)+4));
                            }
                        }
                    }
                    
                    // collision between the player 2 and ball
                    for(int i=0;i<4;i++){
                        if(ballx ==p2x-1){
                            if(bally==p2y+i){
                                // ball touches the right padal ,, direction to go==> left, upleft, downleft
                                ball->change((edir)((rand()%3)+1));
                            }
                        }
                    }
                    // ball touches the bottom wall
                    if(bally ==height-1){
                        ball->change(ball->getdir()==downright ? upright : upleft);
                    }
                    // ball touches the top wall
                    if(bally ==0){
                        ball->change(ball->getdir()==upright ? downright : downleft);
                    }

                    // ball touches right wall --> meaning the player 1 has scored
                    if(ballx== width-1){
                        scoreup(player1);

                    }
                    // ball touches left wall --> meaning the player 2 has scored
                    if(ballx== 0){
                        scoreup(player2);
                        
                    }
        }

        // to run everything
        void run(){
            while(!quit){
                draw();
                input();
                logic();
            }
        }



};

int main(){
    
    cgame c(40,20);
    c.run();
    
    return 0;
}