#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include "myUtils.h"


typedef enum {
    ROUND_FEE = 2,
    PRIZE_MONEY = 5,
    STARTING_MONEY = 10
} DefaultValues;


struct {
    char* Name;
    int currentMoney;
} player;

typedef struct {
    int roundFee, prizeMoney, startingMoney;
} Settings;


//init with default settings
Settings settings = {.roundFee = ROUND_FEE, .prizeMoney=PRIZE_MONEY, .startingMoney= STARTING_MONEY};

void welcomePrompt();


int rollDice() {
    return getRandInt(1,6);
}

void howToPlay() {
    printf("The player is given at the begining of the game %.2f\n", STARTING_MONEY);
    printf("you ");

}

void resetSettings() {
    //set all the values to default
    settings.startingMoney = STARTING_MONEY;
    settings.roundFee = ROUND_FEE;
    settings.prizeMoney = PRIZE_MONEY;
}

//TODO: create setSettings for future custom settings

void playGame() {
    
    int die1, die2, choice;

    //Game stats
    printf("Current money: %d                                      Round fee: %d\n", player.currentMoney, settings.roundFee);
    
    //Round menu:
    
    //ask player to roll dice at the cost of roundFee or quit -> main menu
    //if player runs out of money, then display you're too broke, and tell them to leave



    //GAMEPLAY
    if(player.currentMoney < settings.roundFee) {
        printf("Insufficient funds!\n");

    }

    player.currentMoney -= settings.roundFee;

    die1 = rollDice();
    die2 = rollDice();

    
    if(die1 == die2) {
        printf("You've got a pair!!!\nYou've won %.2f!\n", settings.prizeMoney);
        player.currentMoney += settings.prizeMoney;
    } else {
        printf("You've lost!\n");
    }
}



//MARK: MAIN
int main(int argc, char** arv) {
    srand(time(NULL));
    
    welcomePrompt();
    
    printf("Press Enter to continue...");
    //asks for input and eats it
    inputDevour();
    

    MAIN_MENU:
    int choice = getInt("1-New game\n2-Continue\n3-How to play\n4-Exit=> ", "Invalid choice!\n");

    switch (choice) {

        case 1://New game
            //reset all values to default (for now unless i add settings)
            resetSettings();
            playGame();
            break;

        case 2://Continue
            
            break;

        case 3://How to play
            howToPlay();
            goto MAIN_MENU;
            break;
        case 4:
            goto GAME_END;
            break;
        default:   
            printf("Invalid choice!\n");
            goto MAIN_MENU;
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

