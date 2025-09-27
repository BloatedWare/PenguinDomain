#include <ncurses.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <math.h>
#include <stdlib.h>
#include <stdbool.h>

#define PI 3.141592653589793
//oab_height 8
//oab_width 19

struct Font {
    int letter_height;
    int letter_width;
    char** letters;//will be dynamic, since i want the size to be font dependant
};

void init_font(struct Font* f, int letter_height, int letter_width, FILE* font_file);//give it the adress to fill
void close_font(struct Font* f);//to free the font later

void draw_rectangle(int start_row, int start_col, int end_row, int end_col);
void draw_circle(int center_row, int center_col, int radius);
void draw_line(int start_row, int start_col, int end_row, int end_col);

int main(int argc, char** argv) {
    int width, height, rows, cols, start_row, start_col;
    
    initscr();
    keypad(stdscr, TRUE);//enables keypad + f{1..12} keys (now understands escape sequences)
    curs_set(0);//hide cursor

    getmaxyx(stdscr,rows, cols);
    
    draw_rectangle(10, 20, 40, 50);
    
    
    getch();
    curs_set(1);//unhide cursor
    endwin();
    
    return 0;
}

void draw_rectangle(int start_row, int start_col, int end_row, int end_col) {
    int buffer_rows, buffer_cols;
    getmaxyx(stdscr, buffer_rows, buffer_cols);
    if(start_row < 0 || end_row < 0 || start_col < 0 || end_col < 0) return;
    if(end_row < start_row || end_col < start_col) return;
    if(end_row > buffer_rows || end_col > buffer_cols) return;


    attron(A_STANDOUT);

    for(int i = start_col; i <= end_col; ++i) {
        mvprintw(start_row,i," ");
        mvprintw(end_row,i," ");
    }

    for(int i = start_row; i <= end_row; ++i) {
        mvprintw(i, start_col, "  ");
        mvprintw(i, end_col-1, "  ");//we sub 1, so that it 2spaces end up at end_col exactly
    }

    attroff(A_STANDOUT);
}


void draw_circle(int centers_row, int centers_col, int radius)  {
    int center_x, center_y;
    center_x = centers_col;
    center_y = centers_row;
    int degree_of_rotation = 1;
    double d_theta = (degree_of_rotation/360.0)*2*PI;//10° out of 360°
    double angle = 0;
    int x_pos;
    int y_pos;
    attron(A_STANDOUT);
    for(int i = 0; i < 360/degree_of_rotation;  ++i) {
        x_pos = center_x + round(2*radius*cos(angle));//cols , where each 1 == '  ' aka 2 characters
        y_pos = center_y + round(radius*sin(angle));
        angle += d_theta;//increase angle by 10° each time for 36 times for a full circle
        mvprintw(y_pos, x_pos, "  ");
    }
    attroff(A_STANDOUT);
    refresh();
}


void draw_line(int start_row, int start_col, int end_row, int end_col) {
    //note to self, y is DOWN not UP like normal cartesian system, while x remains
    int start_x, end_x, start_y, end_y;
    int relative_x, relative_y;
    int current_x, current_y;
    int distance;
    double angle;
    start_x = start_col;
    end_x = end_col;
    start_y = start_row;
    end_y = end_row;
    relative_x = end_x - start_x;
    relative_y = end_y - start_y;
    angle = atan2(relative_y, relative_x);

    distance = round(sqrt(relative_x*relative_x + relative_y*relative_y));
    attron(A_STANDOUT);
    for(int i = 0; i <= distance; ++i) {
        current_x = start_x + round(cos(angle)*i);
        current_y = start_y + round(sin(angle)*i);
        mvprintw(current_y, current_x, " ");refresh();
        
    }
    attroff(A_STANDOUT);
}