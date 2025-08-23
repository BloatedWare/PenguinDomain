
#ifndef MY_UTILS_H
#define MY_UTILS_H 

#include <stdbool.h>

void inputDevour();
char* getString(const char* prompt);
bool isDigit(char digit);
bool isNumber(const char* string);
bool isInteger(const char* string);
int getInt(const char* prompt, const char* warningMessage);
int asciiToInteger(const char* str);
double asciiToDouble(const char* string);
int getRandInt(int min, int max);

#endif
