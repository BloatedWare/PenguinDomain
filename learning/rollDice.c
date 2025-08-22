#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include "myUtils.h"


#define STARTING_MONEY 10//dollars
#define ROUND_COST 2//dollars

int getRandInt(int min, int max);
void welcomePrompt();


int rollDice() {
    return getRandInt(1,6);
}


// /* requests for input if the input buffer is empty and then EATS it and sends it to the void
//  * if there happens to be anything in the input buffer it EATS that and sends it to the void
//  * to be added to myUtils.c
//  */
// void inputDevour() {//EOF in case we use EOF for files in the future or we send with a signal
//     int c;
//     while((c =getchar()) != '\n' && c != EOF);
// }

void startGame() {
    int die1, die2;
    
    float money = STARTING_MONEY, cost = ROUND_COST; //set money to float in case i wanted decimal values

    printf("Current money: %g\n", money);
    
}


int main(int argc, char** arv) {
    srand(time(NULL));

    welcomePrompt();
    
    printf("Press Enter to continue...");
    //asks for input and eats it
    inputDevour();


    MAIN_MENU:
    int choice = getInt("1-Play\n2-Exit\n>", "Invalid choice!\n");

    switch (choice) {
        case 1:
            // startGame();
            break;
        case 2:
            goto GAME_END;
            break;
        default:   
            printf("Invalid choice!");
            break;
    }

    GAME_END:
    printf("Thanks for playing!\r");
    fflush(stdout);
    printf("                     \rGoodbye!\n");
    
    return 0;
}


void welcomePrompt() {

     printf("starting");
    fflush(stdout);
    usleep(500000);
    printf(".");
    fflush(stdout);
    usleep(500000);
    printf(".");
    fflush(stdout);
    usleep(500000);
    printf(".");
    fflush(stdout);

    usleep(500000);
    //go back 3 characters and then write 3 spaces (effect of erasing the dots)
    printf("\b\b\b   \b\b\b");
    fflush(stdout);
    

    //go back to empty space and repeat

    printf(".");
    fflush(stdout);
    usleep(500000);
    printf(".");
    fflush(stdout);
    usleep(500000);
    printf(".");
    fflush(stdout);
    usleep(500000);
    
    printf("\r                         \r");
    printf("WELCOOOOME!!!\n");
    sleep(1);
    
    printf("To");
    fflush(stdout);
    usleep(50000);
    
    printf(" RO");
    fflush(stdout);
    usleep(100000);
    
    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("O");
    fflush(stdout);
    usleep(100000);
    
    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("O");
    fflush(stdout);
    usleep(100000);

    printf("L");
    fflush(stdout);
    usleep(100000);

    printf("L");
    fflush(stdout);
    usleep(1);

    printf(" TO");
    fflush(stdout);
    usleep(100000);
    
    printf(" WIN!\n");
    sleep(1);

}

int getRandInt(int min, int max) {
    int randomInt = min + (rand() % (max - min + 1));
    return randomInt;
}
