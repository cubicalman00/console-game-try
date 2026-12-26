#include <unistd.h>
#include <ncurses.h>
#include <locale.h>
#include "world.h"
#include <cstring>
#define width 16 
#define height 8  
#define space  0
#define tree   1
#define player 2
#define grass  3
#define water  4
#define path   5
#define brick  6

//GLOBAL VARIABLES

int running = 1;
int x = 45, y = 45;
int px = 50, py = 50;
int prevC[8][8];
int changed=0;
char prev[8][8];
char prevButton;


//world
/*
0 = grass
1 = Trees - collide 
2 = Player
3 = Tall grass 
4 = Water - collide
5 = Dirt path 
6 = Buildings - collide

*/

// FUNCTION DECLARATION

void even_man(int Key);
void event_up();
void event_down();
void event_left();
void event_right();

void* animation(void*)
{
  
  return NULL;
}


// RENDER - THE DATA TO world

void render()
{
  for(int i = x; i < height + x; i++){
    for (int j = y; j < width + y; j++) {


      //FOR A SINGLE TILE

      for (int k = 0 ; k < 8; k++) {
        for(int l = 0; l < 8; l++){
          
          if (world[i][j] == 0) {
            attron(COLOR_PAIR(SpaceC[k][l]) | A_BOLD);  
            mvaddch(((i-x)*8)+k, ((j-y)*8)+l, ' ');   
            attroff(COLOR_PAIR(SpaceC[k][l]) | A_BOLD); 
         }
          else if (world[i][j] == 1) {
            attron(COLOR_PAIR(TreeC[k][l]) | A_BOLD);
            mvaddch(((i-x)*8)+k, ((j-y)*8)+l, ' ');   
            attroff(COLOR_PAIR(TreeC[k][l]) | A_BOLD);
          }
          else if (world[i][j] == 2) {
            if(PlayerC[k][l] == 0){
              attron(COLOR_PAIR(prevC[k][l]) | A_BOLD);
              mvaddch(((i-x)*8)+k, ((j-y)*8)+l, prev[k][l]);   
              attroff(COLOR_PAIR(prevC[k][l]) | A_BOLD);
              changed=1;
            }
            else{
            attron(COLOR_PAIR(PlayerC[k][l]) | A_BOLD);
            mvaddch(((i-x)*8)+k, ((j-y)*8)+l, Player[k][l]);   
            attroff(COLOR_PAIR(PlayerC[k][l]) | A_BOLD);
            }
            if(changed==1){changed=0;}
          }
          else if (world[i][j] == 3) {
            attron(COLOR_PAIR(TallGrassC[k][l]) | A_BOLD);  
            mvaddch(((i-x)*8)+k, ((j-y)*8)+l, TallGrass[k][l]);   
            attroff(COLOR_PAIR(TallGrassC[k][l]) | A_BOLD);
  
          }
          else if (world[i][j] == 4) {
            attron(COLOR_PAIR(WaterC[k][l]) | A_BLINK);   
            mvaddch(((i-x)*8)+k, ((j-y)*8)+l, Water[k][l]);   
            attroff(COLOR_PAIR(WaterC[k][l]) | A_BLINK);
            
          }
          else if (world[i][j] == 5) {
            attron( COLOR_PAIR(PathC[k][l]) | A_DIM);
            mvaddch(((i-x)*8)+k, ((j-y)*8)+l, Path[k][l]);  
            attroff(COLOR_PAIR(PathC[k][l]) | A_DIM);
          }
          else if (world[i][j] == 6) {
            attron(COLOR_PAIR(BrickC[k][l]) | A_UNDERLINE);
            mvaddch(((i-x)*8)+k, ((j-y)*8)+l, Brick[k][l]);   
            attroff(COLOR_PAIR(BrickC[k][l]) |A_UNDERLINE);
          }      
        }
      }
    }
    printw("\n");
  }
}

//MAIN GAME LOOP

void gameLoop()
{

  while (running) {
    render();
    int key = getch(); // ERR means no key was pressed
    even_man(key);
    refresh();
    erase();
    napms(16);

    //   sleep(1);
  }
}

//EVENT or INPUT

void even_man(int Key){
   switch (Key) {
      case 'w':    event_up();    break;
      case 's':    event_down();  break;
      case 'a':    event_left();  break;
      case 'd':    event_right(); break;
      case 'q':    running = false;         break;
    }
}

void event_up(){
  if(  
    (world[px-1][py] != 1) && 
    (world[px-1][py] != 4) && 
    (world[px-1][py] != 6) && 
    (px  != 0)) {

    change(3);
    prevButton = 'w';

    world[px][py]   = world[px-1][py];
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {        
        prevC[i][j] = TileC[world[px-1][py]][i][j];
        prev[i][j] = Tile[world[px-1][py]][i][j];  
      }
    }
    world[px-1][py] = 2;
    x--;
    px--;    
    erase();
    return;
  }
}

void event_down(){
  if(  
      (world[px+1][py] != 1) && 
      (world[px+1][py] != 4) && 
      (world[px+1][py] != 6) && 
      (px != 99)) {

    change(1);
    prevButton='s';

    world[px][py]   = world[px+1][py];
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
        prevC[i][j] = TileC[world[px+1][py]][i][j];
        prev[i][j] = Tile[world[px+1][py]][i][j];  
      }
    } 
    world[px+1][py] = 2;
    x++;
    px++;
    erase();
    return;
  }
}

void event_left(){
  if (py<=1) {
    return; 
  }
  else if( 
      (world[px][py-1] != 1) && 
      (world[px][py-1] != 4) && 
      (world[px][py-1] != 6)  
      ) {
 
    change(7);
    prevButton='a';

    world[px][py]   = world[px][py-1];
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
        prevC[i][j] = TileC[world[px][py-1]][i][j];
        prev[i][j] = Tile[world[px][py-1]][i][j];  
      }
    }
    world[px][py-1] = 2;
    erase();
    y--;
    py--;
    return;
  }
}

void event_right(){
  if( 
     (world[px][py+1] != 1) && 
      (world[px][py+1] != 4) && 
      (world[px][py+1] != 6) && 
      (py != 99)) {
 
    change(5);
    prevButton='d';

    world[px][py]   = world[px][py+1];
    for (int i = 0; i < 8; i++) {
      for (int j = 0; j < 8; j++) {
        prevC[i][j] = TileC[world[px][py+1]][i][j];
        prev[i][j] = Tile[world[px][py+1]][i][j];
      }
    }
    world[px][py+1] = 2;
    y++;
    py++;
    erase();
    return;    
  }
}



int main()
{
  setlocale(LC_ALL, "");
  initializeMap();
  initscr();
  start_color();
  use_default_colors();

  init_pair(11, 180, 180); 
  init_pair(12, 179, 179);
  init_pair(0,100, 100);
  init_pair(1, 76, 76);
  init_pair(2, 94, 94);
  init_pair(3, 40, 40);
  init_pair(8, COLOR_RED, COLOR_WHITE);
  init_pair(9, COLOR_WHITE, COLOR_CYAN);
  init_pair(10, COLOR_WHITE, COLOR_YELLOW);
  init_pair(13, COLOR_GREEN, COLOR_BLACK);
  init_pair(14, COLOR_WHITE, COLOR_WHITE);
  init_pair(15, 137 , 137);
  init_pair(16, 64, 64);
  init_pair(18, 18, 18);
  //init_pair(18, 18, 18);
  

  





  change(0);
  keypad(stdscr, TRUE);
  timeout(0); 
  gameLoop();
  endwin();


  

  return 0;
}
