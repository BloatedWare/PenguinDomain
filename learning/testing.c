#include <stdio.h>
#include "myUtils.h"

int main() {

    int number;
    char asciiNum[11];


    printf("Enter a number: ");
    scanf(" %s", asciiNum);
    number = asciiToInteger(asciiNum);
    
    printf("Enter number is: %d\n", number);
    
    
    return 0;
}