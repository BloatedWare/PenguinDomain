#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "ascii_utils.h"

char* read_file(const char* path) {
    if(path == NULL) return NULL;
    
    size_t file_size = 0, read_bytes = 0;
    FILE* fptr;
    char *buffer;
    
    
    fptr = fopen(path, "r");
    if(fptr == NULL) {
        return NULL;
    }

    if (fseek(fptr, 0, SEEK_END) == -1) {
        fclose(fptr);
        return NULL;
    }

    file_size = (size_t)ftell(fptr); /*
    typecasting here feels dumb, but apparently since ftell returns offset 
    (can be negative and they say typecast to size_t)  ¯\_(ツ)_/¯\
    */
    if(fseek(fptr, 0, SEEK_SET) == -1) {//reset cursor to start (this was the source of the bug) forgor!
        fclose(fptr);
        return NULL;
    }
    buffer = (char*)malloc(sizeof(char)*(file_size+1));
    if(buffer == NULL) {
        fclose(fptr);
        return NULL;
    }

    read_bytes = fread(buffer, 1, file_size, fptr);
    if(read_bytes < file_size) {
        free(buffer);//don't forget to not memory leak
        fclose(fptr);
        return NULL;
    }
    buffer[file_size] = '\0';
    fclose(fptr);
    return buffer;
}

bool init_font(struct Font* f, const char* font_file_path) {
    char* keywords[] = {"SPACE_WIDTH", "LETTER_SPACING"};
    char keywords_size = sizeof(keywords)/sizeof(keywords[0]);

    int* font_keyword_ptrs[] = {&f->space_width, &f->letter_spacing};
    //size will be the same as number of keywords
    /*
    To explain this, i made this, so i can easily add and remove keywords, and make it
    easily scalable, just add new keyword, store address of part to store value of 
    keyword (if found) and boom
    */

    char* font_file = read_file(font_file_path);//remember to free if allocated
    char temp[10];//gave it 10 for now might change it later;
    int file_cursor, temp_cursor;
    if(font_file == NULL) return false; //false upon failure to properly initialize font

    file_cursor = 0;
    temp_cursor = 0;

    //Getting the Height of the font
    if(font_file[0] != 'H') {
        free(font_file);
        return false;
    }
    
    while(font_file[file_cursor] != '\n' && temp_cursor < 9) {//this was before i knew i could use memcpy for this -_-
        temp[temp_cursor] = font_file[file_cursor];
        ++file_cursor;
        ++temp_cursor;
    }
    temp[temp_cursor] = '\0';
    
    f->letter_height = atoi((temp+2));//skips "H:" and reads number after it -> integer
    
    //geting value the Width of each letter
    for(int i = 0; i < 26; ++i) {
        
        ++file_cursor;//we move to next row because after \n
        temp_cursor = 0; //reset temp ctr
        
        if(font_file[file_cursor] != ('a' + i)) {
            free(font_file);
            return false;  
        } 
        
        while(font_file[file_cursor] != '\n' && temp_cursor < 9) {
            temp[temp_cursor] = font_file[file_cursor];
            ++file_cursor;
            ++temp_cursor;
        }

        temp[temp_cursor] = '\0';
        f->letters[i].width = atoi(temp+2);
    }


    ++file_cursor;//we move to next row because after \n
    temp_cursor = 0; //reset temp ctr
        
    for (int i = 0; i < keywords_size; ++i) {
        int keyword_size = strlen(keywords[i]);
        for (int keyword_cursor = 0; keyword_cursor < keyword_size; ++keyword_cursor) {
            if(font_file[file_cursor] == keywords[i][keyword_cursor]) {
                file_cursor++;
                continue;
            } 
            //case where keywords don't match the words in the file
            goto failed_to_init_font;//i made it so that it would go to this part
            //cuz i m too unbothered to keep repeating the same section

        }
        //Processing is only reach if keyword matches
        if(font_file[file_cursor] != ':') goto failed_to_init_font;
        ++file_cursor;

        temp_cursor = 0;

        while(font_file[file_cursor] != '\n') {
            temp[temp_cursor] = font_file[file_cursor];
            ++temp_cursor;
            ++file_cursor; 
        }
        temp[temp_cursor] = '\0';
        *font_keyword_ptrs[i] = atoi(temp);

        //move on to next keyword
        ++file_cursor;//move on to next line (after \n)
    }

    // if(font_file[file_cursor] != 'S' || font_file[file_cursor+1] != 'W') {//because space width is SW:n
    //     free(font_file);
    //     return false;  
    // } 
    
    // while(font_file[file_cursor] != '\n' && temp_cursor < 9) {
    //     temp[temp_cursor] = font_file[file_cursor];
    //     ++file_cursor;
    //     ++temp_cursor;
    // }
    //  f->space_width = atoi(temp+3);
    

    //initialize_matrix
    for(int i = 0; i < 26; ++i) {
        f->letters[i].matrix = (char**)malloc(sizeof(char*)*(f->letter_height));
        for(int j = 0; j < f->letter_height; ++j) {
            f->letters[i].matrix[j] = (char*)malloc(sizeof(char)*(f->letters[i].width + 1));
        }
    }
    
    ++file_cursor;//we are already at lie JUST before the first row of letters so +1
    // printf("%c", font_file[file_cursor+8]);
    for(int i = 0; i < f->letter_height; ++i) {//goes row by row copying each into their letter
        for(int j = 0; j < 25; ++j) {//takes a part of the line into each letter and repeats for each row
            memcpy(f->letters[j].matrix[i], font_file+file_cursor, f->letters[j].width);
            f->letters[j].matrix[i][f->letters[j].width] = '\0';
            file_cursor+= f->letters[j].width + 2;//we read width bytes so move that many bytes + 2 spaces (distance between letters)
        }
        //case of z
        memcpy(f->letters[25].matrix[i], font_file+file_cursor, f->letters[25].width);//for z
        f->letters[25].matrix[i][f->letters[25].width] = '\0';
        file_cursor+= f->letters[25].width + 1;// + z width makes it point at the end of row, at \n so we add 1 to move to next row, we repeat this
    }

    free(font_file);
    return true;
    
    failed_to_init_font:
    free(font_file);
    return false;
            
}    
            
            
void close_font(struct Font* f) {
    if(f == NULL) return;
    //MAKE SURE THE FONT DOESN'T HAVE FREED ARRAYS in the MATRIX, OR ERRORS WILL HAPPEN
    for(int i = 0; i < 26; ++i) {//goes through each letter
        if(f->letters[i].matrix != NULL) {//if the letter matrix is not already NULL (assuming it's pointing to a valid address)
            for(int j = 0; j < f->letter_height; ++j) {//goes through each row of the matrix freeing it
                if(f->letters[i].matrix[j] != NULL) {
                    free(f->letters[i].matrix[j]);
                    f->letters[i].matrix[j] = NULL; //to not accidently touch this value
                }
            }
            free(f->letters[i].matrix) ;
            f->letters[i].matrix = NULL;//to not accidently touch this value
        }
    }

}

void putcharw_font(int row, int col, struct Font font, char c) {
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    if(row < 0 || row >= rows) return;
    if(col < 0 || col >= cols) return;

    if(tolower(c) == ' ') {//in case it's a space


        for(int i = 0; i < font.letter_height; ++i) {
            for(int j = 0; j < font.space_width; ++j) {
                mvprintw(row + i, col + j, " ");
            }
        }


        return;
    }

    if(tolower(c) < 'a' || tolower(c) > 'z') return;
    for(int i = 0; i < font.letter_height; ++i) {
        mvprintw(row + i, col,"%s",font.letters[tolower(c) - 'a'].matrix[i]);
    }
}

void clearcharw_font(int row, int col, struct Font font, char c) {
    //basically a letter takes space in the screen, say a rectangle, we will clear exactly that rectangle
    int rows, cols;
    getmaxyx(stdscr, rows, cols);//get current ncurses buffer rows and cols
    if(row < 0 || row >= rows) return;
    if(col < 0 || col >= cols) return;
    char letter = tolower(c);
    if(letter < 'a' || letter > 'z') return;
    for(int i = 0; i < font.letter_height; ++i) {
        for(int j = 0; j < font.letters[letter - 'a'].width; ++j) {
            mvprintw(row+i, col+j, " ");
        }

    }
}
