#include <stdio.h>
#include <stdlib.h>
#include <time.h>


int main() {
    
    srand(time(NULL));
    int max, min;
    int answer, guess, attempsLeft = 7;


    
    printf("WELCOOME!\nThis is a guessing game where you have to guess a number.\nPress any key to continue...");
    getchar();


    //game setting, doesn't have any user input checking.
    printf("Set the biggest value (MAX) you want to get: ");
    scanf(" %d", &max);

    while(1) {
        printf("Set the smallest value (min) you want to get: ");
        scanf(" %d", &min);
        if(min >= max) {
            printf("the smallest value (min) needs to be STRITCLY LESS than the (MAX) value!\n");
            continue;
        }
        //only reaches here if max > min
        break;
    };


    printf("How many attemps would you like to have ?\n=> ");
    scanf(" %d", &attempsLeft);

    printf("\nChoose a number between %d and %d!\n", min, max);

    //set answer to random between (min, max)
    answer = min + rand() % (max - min + 1);
    
    while(attempsLeft > 0) {
        
        printf("Your guess: ");
        scanf(" %d", &guess);
        if(guess < min || guess > max) {
            printf("Please stay within the given range [%d, %d]!\n", min, max);
            continue;
        }

        if(attempsLeft > 1) {

            if(guess > answer) {
                printf("go lower!\n");
                --attempsLeft;
            } else if (guess < answer) {
                printf("go higher!\n");
                --attempsLeft;
            } else {
                printf("YOU GOT IT!!!!!\n");
                break;
            }
        } else {
            if(guess == answer) {
                printf("YOU GOT IT!!!!!\n");
            } else {
                printf("You LOST :C\nthe magic number was: %d\n", answer);
            }
            break;
        }
    }
    printf("Goodbye!\n");


    return 0;
}
