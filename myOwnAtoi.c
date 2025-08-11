#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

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

int main() {

    int convertedString;
    char* numberString = "  -29434";

    convertedString = asciiToInteger(numberString);
    printf("converted string is: %d\n", convertedString);

    return 0;
}