#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "myUtils.h"

int main() {
    
    srand(time(NULL));
    int max, min;
    int choice, answer, guess, attempsLeft;


    //START PROMPT
    printf("WELCOOME!\nThis is a guessing game where you have to guess a number between 2 values [min, MAX].\nPress ENTER to continue...\n");
    
    //eat any character
    getchar();
    fflush(stdout);
   
    MENU:
    choice = getInt("1- Play.\n2- Exit the game.\nchoice: ", "Invalid choice!\n");

    switch(choice) {
        case 1:
            //proceed to game section
            break;
        
        case 2:
            goto EXIT_GAME;
            break;
        default:
            printf("Invalid choice!\n");
            goto MENU;
            break;
    }

    ////game settings, doesn't have any user input checking.
    ////EDIT: NOT ANYMORE!!

    //Round settings
    max = getInt("Set the upper limit (MAX) you want: ", "Please Enter a valid whole number\n");

    while(1) {
        min = getInt("Set the lower limit (min) you want: ", "Please Enter a valid whole number\n");

        if(max > min) {
            break;
        }
        printf("the smallest value (min) needs to be STRITCLY LESS than the (MAX) value!\n");
    };

    attempsLeft = getInt("How many attemps would you like to have ?\n=> ", "Please Enter a valid whole number\n");


    if(attempsLeft == 0) goto ROUND_END;

    //ROUND SECTION
    printf("\nChoose a number between %d and %d!\n", min, max);

    //set answer to a random number between (min, max)
    answer = min + rand() % (max - min + 1);
    
    while(attempsLeft > 0) {
        
        guess = getInt("Your guess: ", "Please give whole numbers!\n");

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
                printf("\nYOU GOT IT!!!!!\n");
                break;
            }
        } else {
            printf("\n");
            if(guess == answer) {
                printf("YOU GOT IT!!!!!\n");
            } else {
                printf("You LOST :C\nthe answer was: %d\n", answer);
            }
            break;
        }
    }

    ROUND_END:
    printf("\n");
    printf("Wanna play again?\n");
    goto MENU;

    EXIT_GAME:
    printf("\nGoodbye!\n");

    return 0;
}
