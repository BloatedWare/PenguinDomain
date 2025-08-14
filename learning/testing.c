#include <stdio.h>
#include <stdlib.h>
#include "myUtils.h"
#include <stdbool.h>
#include <string.h>

int main() {

    char* number = getString("Enter a number: ");
    printf("%s\n", isNumber(number)? "true" : "false");
    
    return 0;
}