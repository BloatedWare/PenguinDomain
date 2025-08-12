#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALLOCATION_FAILED 1
#define BUFFER_SIZE_INCREMENT 2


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
    
    input = (char*)malloc(sizeof(char)*usedBufferSize+1);//+1 for the \0
    
    strcpy(input, buffer);
    return input;
}
