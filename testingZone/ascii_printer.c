#include <stdio.h>
#include <ncurses.h>
#include <ctype.h>
#include "ascii_utils.h"

#define INSUFFICIENT_ARGS 100 //i guess 100 means not enough args idk
#define INVALID_FONT_PATH 101 //invalid font_path

void printw_font(int start_row, int start_col, struct Font font, const char* string);




int main(int argc, char** argv) {

    struct Font font;
    int current_row, current_col;
    if (argc <= 2) {
        return INSUFFICIENT_ARGS;
    } 

    if (init_font(&font, argv[1]) == false)  {
        return INVALID_FONT_PATH;
    }

    
    initscr();
    keypad(stdscr, TRUE);//enable arrows , F-keys
    curs_set(0);//hide cursor
    noecho();

    current_row = 0;
    current_col = 0;

    printw_font(0, 10, font, argv[2]);


    char c = getch();
    getch();
    curs_set(1);//un-hide cursor
    endwin();
    return 0;
}

void printw_font(int start_row, int start_col, struct Font font, const char* string) {
    
    int current_row = start_row, current_col = start_col, max_row, max_col, letter_row_gap;
    int min_letter_width;

    min_letter_width = font.letters[0].width;
    for (int i = 1; i < 26; ++i) {
        if (font.letters[i].width < min_letter_width ) min_letter_width = font.letters[i].width;
    }

    letter_row_gap = 2;//default is 2...for now
    char c;
    getmaxyx(stdscr, max_row, max_col);
    if(start_row+font.letter_height > max_row) return;
    if(start_col+min_letter_width > max_col) return; //if the thinnest letter can't fit, then none of the others will
    while ((c = tolower(*string)) != '\0') {
        
        if (c >= 'a' && c <= 'z') {
            if(current_col+font.letters[c - 'a'].width > max_col) {
                if(current_row + font.letter_height*2 + letter_row_gap > max_row) return;
                current_row += font.letter_height + letter_row_gap;//2 is veritcal letter spacing ( for now hehe >:) )
                current_col = start_col;
            }

            putcharw_font(current_row, current_col, font, c);
            current_col+= font.letters[c -'a'].width + font.letter_spacing;
            
        } else if (c == ' ') {
            if(current_col+font.space_width > max_col) {
                if(current_row + font.letter_height*2 + letter_row_gap > max_row) return;
                current_row += font.letter_height + letter_row_gap;//2 is veritcal letter spacing ( for now hehe >:) )
                current_col = start_col;
            }
            putcharw_font(current_row, current_col, font, c);
            current_col+= font.space_width + font.letter_spacing;
            
        }
        
        ++string;
    }

    
}