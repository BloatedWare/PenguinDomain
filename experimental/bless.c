#include <signal.h>
#include <sys/ioctl.h>
#include <ncurses.h>
#include <unistd.h>
#include <stdlib.h>

//stole it from the guys' Wordle project
#define MENU_WIDTH  144 
#define MENU_HEIGHT  35 


void winch_handler(int sig) {
    int rows, cols, warning_row;
    struct winsize win;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &win);//Terminal Input Output Control Get WINdow SiZe
    rows = win.ws_row;
    cols = win.ws_col;
    warning_row = (rows-4)/2;//4 is the height
    resize_term(rows, cols);
    clear();

    if(rows <= 4 || cols <= 41) {
        mvprintw((rows-1)/2, (cols-18)/2 , "FUCK THIS I AM OUT");refresh();
        sleep(1);
        endwin();
        exit(0);
    } else if(rows <= 7 || cols <= 48 ) {
        mvprintw((rows-1)/2,(cols-28)/2,"Please don't shrink further!");refresh();
    } else if(rows < MENU_HEIGHT || cols < MENU_WIDTH) {
        mvprintw(warning_row++, (cols-24)/2, "Terminal size too small:");
        mvprintw(warning_row++, (cols-20)/2, "Width= %d Height= %d", cols, rows);
        mvprintw(warning_row++, (cols-27)/2, "Needed for current process:");
        mvprintw(warning_row++, (cols-20)/2, "Width =%d Height= %d", MENU_WIDTH, MENU_HEIGHT);
        refresh();
    } else {
        mvprintw((rows - 1)/2, (cols-11)/2,"we are good");refresh();
    }

}


int main(int argc, char **argv) {
    int rows, cols, warning_row, pressed_key;
    initscr();
    /*enable keybad + f1..f12 (makes the getch and (wgetch i think) interpret escape sequences ,up arrow sends )
        27[A which is three characters, so 27 is sent to getch and [A is left out, which you will see
        but with keypad(stdscr, TRUE) it now see 27 so it knows it's an escape character so it interprets 
        27[A as ARROW_UP 
    */
    keypad(stdscr, TRUE);
    //handle win change after ncurses had been launched
    signal(SIGWINCH, winch_handler);
    raise(SIGWINCH);
    pressed_key = getch();
    clear();
    getmaxyx(stdscr, rows, cols);
    mvprintw((rows - 1)/2, (cols - 15)/2,"pressed key: %d", pressed_key);refresh();
    sleep(2);
    endwin();
    return 0;
}