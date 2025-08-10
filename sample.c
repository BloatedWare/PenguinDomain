#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MIN 0
#define MAX 100


int main() {
    
    srand(time(NULL));

    int randVal, guess, attempsLeft = 7;

    randVal = MIN + rand() % (MAX - MIN + 1);//random[MIN, MAX]
    printf("WELCOOME!\nThis is a guessing game where you have to guess number.\nPress any key to continue...");
    getchar();
    printf("\nChoose a number between %d and %d:\n", MIN, MAX);
    while(attempsLeft > 0) {
        
        printf("=> ");
        scanf(" %d", &guess);
        if(guess < MIN || guess > MAX) {
            printf("Please stay within the given range [%d, %d]!\n", MIN, MAX);
            continue;
        }

        if(attempsLeft > 1) {

            if(guess > randVal) {
                printf("go lower!\n");
                --attempsLeft;
            } else if (guess < randVal) {
                printf("go higher!\n");
                --attempsLeft;
            } else {
                printf("YOU GOT IT!!!!!\n");
                break;
            }
        } else {
            if(guess == randVal) {
                printf("YOU GOT IT!!!!!\n");
            } else {
                printf("You LOST :C\nthe magic number was: %d\n", randVal);
            }
            break;
        }
    }
    printf("Goodbye!\n");


    return 0;
}
