#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>


#define BAD_EXIT -1

struct Font {
    struct Letter{
        int width;
        char **matrix;//stores a height rows of width colomns of each letter
    } letters[26];//you can declare a struct, and a variable of it's type or a pointer to struct or even an array

    int letter_height;

};




bool init_font(struct Font* f, const char* font_file_path);//give it the adress to fill
void close_font(struct Font* f);//to free the font later
char* read_file(const char* path);

int main(int argc, char **argv) {
    
    // char buffer[1024];//will act as intermediate bufer
    // if(argv[1] == NULL) {//meaning no arguemnt after program call
    //     return BAD_EXIT;
    // }
    
    struct Font oab;


    bool success = init_font(&oab, "fonts/oab_font.txt");
    if(success) {
        printf("\nsuccess\nletter_height: %d\n", oab.letter_height);
        

        for(int i = 0; i < oab.letter_height; ++i) {
            printf("%s\n", oab.letters[5].matrix[i]);
        }
    } else {
        printf("failure\n");
    }
    return 0;
}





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

    
    //initialize_matrix
    for(int i = 0; i < 26; ++i) {
        f->letters[i].matrix = (char**)malloc(sizeof(char*)*(f->letter_height));
        for(int j = 0; j < f->letter_height; ++j) {
            f->letters[i].matrix[j] = (char*)malloc(sizeof(char)*(f->letters[i].width + 1));
        }
    }
    
    file_cursor+=2;//move after the \n\n and be in first row of the ascii art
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
     
            
}    
            
            
         




//first attempt of read_file
// char* read_file(const char* path) {
//     size_t buff_size = 1024;//initial size (1024 is already too much but i like the number)
//     size_t used_bytes = 0;
//     char* buffer;
//     FILE* fptr = fopen(path, "r");
//     int c;
//     if(path == NULL) return NULL;
//     if(fptr == NULL) {
//         perror("fopen");
//         return NULL;
//     }

//     buffer = (char*)malloc(sizeof(char)*buff_size);
//     if(buffer == NULL) return NULL;

//     while((c = fgetc(fptr)) != EOF) {
//         if(used_bytes + 2 > buff_size) {//because used_bytes + character i just got + \0 <= buff_size is good, more than this is bad
//             buff_size *= 2;//double the buffer_size;
//             buffer = (char*)realloc(buffer, sizeof(char)*buff_size);
//             if(buffer == NULL) return NULL;

//         }
//         buffer[used_bytes++] = c;//used_bytes is always the index of after filled blocks of an array

//     }
//     buffer[used_bytes] = '\0';
//     buffer = (char*)realloc(buffer, sizeof(char)*(used_bytes+1));//we add 1 extra for \0 and make buffer exactly as big as what we read
//     if(buffer == NULL) return NULL;
//     return buffer;
// }
