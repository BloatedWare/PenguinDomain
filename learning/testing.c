#include <stdio.h>
#include <stdlib.h>
#include "myUtils.h"
#include <stdbool.h>
#include <string.h>

int main() {

    int num = getInt("Enter a number: ", NULL);
    printf("%d\n", num);
    
    return 0;
}