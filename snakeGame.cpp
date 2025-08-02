#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>
#include <utility>
#define HEIGHT 20
#define WIDTH 20
using namespace std;
/*
* Snake
* A simple console snake-like game :
* - drawGrid : 20 x 20 grid. 1 = wall, 0 = empty, 2 = snake body, 3 = food
* - Food : Generate a random position for the food
* - Snake : Generate a random position for the snake
* - move : End the game if the snake collides with the wall or with its own body
* - keyPress : 'w' = up, 's' = down, 'd' = right, 'a' = left
*/
class Food {
      public :
      int foodX , foodY ; 

      // Generate a random position for the food

    public:
      void generateFood(int grid[HEIGHT][WIDTH] ) { 
      do { 
          foodX = rand()%(HEIGHT-2)+1;
          foodY= rand()%(WIDTH-2)+1; }
          while (grid[foodX][foodY]!=0);
          grid[foodX][foodY] = 3;   
      }
        };

struct Position {
          int x;
          int y;
};

class Snake{
    public:
    enum Direction{ Up,Down,Right,Left};
      Direction dire = Right ; 
    int score = 0 ;
    vector<Position>body ; 
    int HeadX , HeadY;
    bool gameOver = false;
    int  grid[HEIGHT][WIDTH]={0};

    public:
    Snake () {
        // Generate a random position for the snake
         srand(time(NULL));
         HeadX = rand() %(HEIGHT-2)+1;
         HeadY = rand() %(WIDTH-2)+1;
         body.push_back(Position{HeadX,HeadY});
         body.push_back(Position{HeadX,HeadY-1});
         body.push_back(Position{HeadX,HeadY-2});    
      } 
      // Draw the game grid
     void drawGrid(Food& f){
      
        system("cls");
      for ( int i =0 ; i < HEIGHT; i++){
                for ( int j=0 ; j < WIDTH; j++) { 
                     grid[i][j] = 0;
                }} 
         for ( int i =0 ; i < HEIGHT; i++){
                for ( int j=0 ; j < WIDTH; j++) { 
                if (i== 0 || i == HEIGHT-1 || j==0 || j == WIDTH-1)
                grid[i][j] = 1;
                }} 
         for (auto segment : body ) {
                   int x = segment.x ; 
                   int y = segment.y ;
             if (score==1) // Change the snake's color based on the current score
               grid[x][y]= 4;
             else if(score==10) 
               grid[x][y]= 5;
             else if (score>10)
               grid[x][y]= 6;
             else 
               grid[x][y]= 2;
                }
                grid[f.foodX][f.foodY] = 3; 

        for(int i = 0 ; i < HEIGHT ; i++){
           for(int j = 0 ; j < WIDTH ; j++){
               
              switch(grid[i][j]) {
                 case 0:
                     cout<< "\033[1;40m  \033[0m"; // empty (whight)
                     break;
                 case 1:
                     cout<< "\033[1;46m  \033[0m"; // wall (blue)
                     break;
                 case 2:
                     cout<< "\033[1;45m  \033[0m"; // snake body (porpel)
                     break;
                 case 3:
                     cout<< "\033[1;41m  \033[0m"; // food (red)
                     break; 
                 case 4:
                     cout<< "\033[1;43m  \033[0m"; // snake body if score = 1 (red)
                     break;   
                case 5:
                     cout<< "\033[1;44m  \033[0m"; // snake body if score = 10 (red)
                     break;       
                case 6:
                     cout<< "\033[1;46m  \033[0m"; // snake body if score > 10 (red)
                     break;     
             }  
            }
             cout<< "\n";
        }
     }

    void move(Food& f){

      Position newHead = body[0];
        switch(dire) {
        case Up: newHead.x--; break;
        case Down: newHead.x++ ; break;
        case Right: newHead.y++; break;
        case Left: newHead.y--; break; 
      }
     //End the game if the snake collides with the wall or with its own body
      if (grid[newHead.x][newHead.y] == 1 || grid[newHead.x][newHead.y] == 2) {
        gameOver = true;
        return;
    }
    // Increase the snake's length when it eats the food
     body.insert(body.begin() , newHead );

     // Increase the score if the snake eats the food
     if(newHead.x == f.foodX && newHead.y == f.foodY  ){
         score += 1;
         if (score==1) { 
           system("cls");
           cout<<"well done 🎉🎉🎉🎉🎉 "<<endl;
           cout<<"press any key to continue "<<endl;
           _getch();}

        else if (score==10) {
           cout<<"Congratulations🎊🎊🎊🎊🎊 " <<endl ;
           cout<<"press any key to continue "<<endl;
           _getch(); }

        else if (score>10){
            cout<<"Wow that's a lot for one day 😍🤩🥳"<<endl;
            cout<<"press any key to continue "<<endl; 
            _getch(); }
            f. generateFood(grid);
     }
     else
        {
           body.pop_back();
        } 
    }
}; 

class GameController{

    public:
      // Check the pressed key and move the snake accordingly ('w' = up, 's' = down, 'd' = right, 'a' = left)
      void keyPress(Snake&snake1) {
           if (_kbhit()) {
            char key =_getch();
            switch(key) {
              case'w': snake1.dire=Snake::Up; break;
              case's': snake1.dire=Snake::Down; break;
              case'd': snake1.dire=Snake::Right; break;
              case'a': snake1.dire=Snake::Left; break; 
             }           
        }
}
         // Main game loop
        void run(Snake&snake1 , Food& f){
          while (!snake1.gameOver)
          {
            keyPress(snake1);
            snake1.move(f);
            snake1.drawGrid(f);
            Sleep(200);
          }
        }

       void gameOver(Snake&snake1){
        if(snake1.gameOver){
        system("cls");
        cout<< "_________________________________________"<<endl;
        cout<< "~~~~~~~~~~~~~ Game Over ~~~~~~~~~~~~~"<<endl;
        cout<< "_________________________________________"<<endl;
        cout<<"score : "<< snake1.score<<endl;
        getch();
        }
      }

      void instructions(){
        system("cls");
        cout<<"============== How to play ============== "<<endl;
        cout<<"  Avoid hitting the wall or the snake's body.    "<<endl;
        cout<<"  Press the following buttons to move the snake: "<<endl;
        cout<<"              'w' : up "<<endl;
        cout<<"              's' : down "<<endl;
        cout<<"              'd' : right "<<endl;
        cout<<"              'a' : left "<<endl;
        cout<<"  Press any key to start : ";
        getch();
      }

      void play(){
        system("cls");
        Snake s;
        Food f;
        f.generateFood(s.grid);
        Sleep(100);
        run(s , f);
        gameOver(s);
      }
};  

int main() {
    GameController g ;
    while(true) {
    g.instructions();
    g.play();
    cout<<"press any key to go back or press 'y' to exit "<<endl;
    char again =_getch();
    if (again=='y'||again=='Y'){
    break;
    }
}
return 0;
}