#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "myUtils.h" /*added this, so functions' defintion order doesn't matter and they can call
                       each other!*/


#define ALLOCATION_FAILED -3
#define BUFFER_SIZE_INCREMENT 1024


/* requests for input if the input buffer is empty and then EATS it and sends it to the void
 * if there happens to be anything in the input buffer it EATS that and sends it to the void
 * to be added to myUtils.c
 */
void inputDevour() {//EOF in case we use EOF for files in the future or we send with a signal
    int c;
    while((c =getchar()) != '\n' && c != EOF);
}


// remember to free returned pointer
char* getString(const char* prompt) {

    int bufferSize = BUFFER_SIZE_INCREMENT;
    int c, usedBufferSize = 0;
    char *input = NULL, *buffer = (char*)malloc(sizeof(char)*bufferSize);//intial buffer

    if(buffer == NULL) {
        exit(ALLOCATION_FAILED);
    }
    
    printf("%s", prompt);

    while((c = getchar()) != '\n') {
        if(usedBufferSize+1 >= bufferSize) {
            bufferSize += BUFFER_SIZE_INCREMENT;
            buffer = (char*)realloc(buffer, sizeof(char)*bufferSize);

            if(buffer == NULL) {
                exit(ALLOCATION_FAILED);
            }
        }

        buffer[usedBufferSize++] = c;    
    }  

    buffer[usedBufferSize] = '\0';
    
    input = (char*)malloc(sizeof(char)*usedBufferSize+1);//+1 for the '\0'
    if(input == NULL) {
        exit(ALLOCATION_FAILED);
    }

    strcpy(input, buffer);
    //FORGOT TO FREE BUFFER!  
    free(buffer);
    return input;
}



//MARK: Numbers

bool isDigit(char digit) {

    if(digit < '0' || digit > '9') return false;
    return true;
}

bool isNumber(const char* string) {
    if(string == NULL) return false;
    while(*string == ' ') ++string;//skip spaces
    if(*string == '+' || *string == '-') ++string;//skip if first non space character is (+/-)

    do {//first check will see if it's \0 after (+/-)
        if(*string == '.') {
            ++string;//move after first dot
    
            //checks if after dot everything is a valid integer
            do {//first check is to see if at least the first character is a digit (handles \0 as well)
            
                if(!isDigit(*string)) return false;
                ++string;
    
            } while(*string != '\0');
    
        } else if(isDigit(*string)) {
            ++string;
        } else {
            return false;
        }
    } while(*string != '\0');
    return true;

}


bool isInteger(const char* string) {
    
    if(string == NULL) return false;

    while(*string == ' ') {//skip spaces
        ++string;
    }

    //first non space character
    if(*string == '+' || *string == '-') ++string;

    do {//first check is to see if at least the first character is a digit (handles \0 as well)
        
        if(!isDigit(*string)) return false;
        ++string;

    } while(*string != '\0');

    return true;
}


int asciiToInteger(const char* str) {
    //assuming given string always ends with \0 like a proper one
    if(str == NULL) return 0;
    bool isNegative = false;
    int number = 0;
    
    //skips leading spaces
    while(*str == ' ') ++str;
    
    //meets first non space character
    switch (*str) {
        case '-':
            isNegative = true;
        case '+':
            ++str;
            break;
    }

    while(*str != '\0') {
        if(*str < '0' || *str > '9') { //is NOT a digit
            return 0;
        }
        
        number = number*10 + (*str - '0'); //ASCII(0) + Digit = ASCII(Digit)
        ++str;
    }
    
    return (isNegative)? -number : number; 
}


//getInt(prompt)
int getInt(const char* prompt, const char* warningMessage) {

    char *userInput = NULL;
    int number = 0;
    while(1) {
        
        userInput = getString(prompt);
        
        if(isInteger(userInput)) break;
        if(warningMessage == NULL) break;//only loops if warningMessage != NULL && we still didn't get an integer input
        printf("%s", warningMessage);
        free(userInput);
    }
    
    number = asciiToInteger(userInput);
    //do not forget TO FREE!!!!
    free(userInput);
    return number;
}


double asciiToDouble(const char* string) {
    if(string == NULL) return 0.0;
    double divider = 10;
    double fractionalPart = 0, number = 0;
    int decimalPart = 0;
    bool isNegative = false;

    //skip spaces
    while(*string == ' ') ++string;

    switch(*string) {
        case '-':
            isNegative = true;
        case '+':
            ++string;
            break;
    }

    while(*string != '\0') {
        
        //fraction handler
        if(*string == '.') {
            ++string;
            do {
                if(!isDigit(*string)) return 0.0;
                fractionalPart += (*string - '0') / divider; //ASCII(0) + digit = ASCII(digit)
                divider *= 10;
                ++string;
            } while(*string != '\0');
            break;//exit out of the outer loop to return final result
        }

        //decimal handler
        if(!isDigit(*string)) return 0.0; 
        decimalPart = decimalPart*10 + (*string - '0'); //ASCII(0) + digit = ASCII(digit)
        ++string;

    }
    
    number = decimalPart + fractionalPart;
    return (isNegative)? -number : number;
    
}

int getRandInt(int min, int max) {
    int randomInt = min + (rand() % (max - min + 1));
    return randomInt;
}