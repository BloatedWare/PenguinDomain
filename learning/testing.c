#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "myUtils.h"
//#include <string.h>

#define NULL_PTR -2

int main() {
    
    char* string = getString("Enter a number: ");
    double number = asciiToDouble(string);
    printf("number=        %.14lf\n", number);

    return 0;
}