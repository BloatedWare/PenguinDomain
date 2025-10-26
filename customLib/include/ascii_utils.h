#ifndef ASCII_UTILS_H
#define ASCII_UTILS_H

#include <stdbool.h>
#include <ncurses.h>

struct Font {
    struct Letter{
        int width;
        char **matrix;//stores a height rows of width colomns of each letter
    } letters[26];//you can declare a struct, and a variable of it's type or a pointer to struct or even an array

    int letter_height;
    int space_width;//per font space
    int letter_spacing;//DUH
};

char* read_file(const char* path);
bool init_font(struct Font* f, const char* font_file_path);//give it the adress to fill
void close_font(struct Font* f);//to free the font later
void putcharw_font(int row, int col, struct Font font, char c);
void clearcharw_font(int row, int col, struct Font font, char c);//acts like clear but only font and letter wise with it's position given as well


#endif