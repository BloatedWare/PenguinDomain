#include <stdio.h>
#include <stdlib.h>
#include "myUtils.h"

int main() {

    char* str = getString("Enter something: ");
    printf("[%s]\n", str);


    free(str);
    
    return 0;
}