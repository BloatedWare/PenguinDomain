#include <ncurses.h>
#include <unistd.h>


#define HEIGHT 15
#define WIDTH 8

int main(int argc, char **argv) {

    int current_number = 0;
    int delay = 50000;
    int rows = HEIGHT;
    int cols = WIDTH*2;
    int top_row;
    int right_col;
    int bottom_row;
    int left_col;

    initscr();
    keypad(stdscr, TRUE);//allow keypad aka numpad


    noecho();//doesn't show back what you wrote
    //getch();//an empty ask for characters
    /*
    printw(char*, ...); works like printf but prints in the current cursor position in ncurses
    move(y, x); moves the cursor to the position you want, with y == ROW and x == COL
    mvprintw(y, x, char*, ...) move(y,x) + printw()
    */

   
   //intialization
   top_row = 0;
   left_col = 0;
   right_col = cols - 1;
   bottom_row = rows - 1;
   
   
    
    while(!((bottom_row - top_row + 1) <= 0 || (right_col - left_col + 1) <= 0)) {
          //draw top row
        for(int i = left_col; i <= right_col; ++i) {
            mvprintw(top_row, i, "%d", (current_number++)%10);
            usleep(delay);
            refresh();
        }

        if((bottom_row - top_row + 1 - 1) < 1) {//basically if the remaining height == current height - 1 from drawing the top line
            break;
        }

        //draw right col
        for(int i = top_row + 1; i <= bottom_row; ++i) {
            mvprintw( i, right_col,"%d", (current_number++)%10);
            usleep(delay);
            refresh();
        }

        
        if((right_col - left_col + 1 - 1) < 1) {//same logic, if remaining width >= 1 we can still draw we lose 1 because we alright lost 1 cell due to right col
            break;
        }

        //draw bottom row
        for(int i = right_col - 1; i >= left_col; --i) {
            mvprintw(bottom_row, i,"%d", (current_number++)%10);
            usleep(delay);
            refresh();
        }

        if((bottom_row - top_row + 1 - 2) == 0) { // we check if remaining height >= 1, we subtract 2 because top and bottom took 2 cells
            break;
        }

        //draw left col
        for(int i = bottom_row - 1 ; i >= top_row + 1 ; --i) {
            mvprintw(i ,left_col, "%d", (current_number++)%10);
            usleep(delay);
            refresh();
        }
        

        /*BECAUSE we drew all the edges of out matrix, we have lost a cell in top and bottom and left and right,
        so we update to now work with inner box */
        ++top_row;
        --right_col;
        --bottom_row;
        ++left_col;


    }

    mvprintw(20, 30,"Done!");
    getch();
    endwin();
    return 0;
}