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

//MARK: Player
struct {//this will be what is affected at each playthrough
    // char* name; maybe in the future
    int currentMoney;
} player;



//MARK: Settings
typedef struct {
    int roundFee, prizeMoney, startingMoney;
} Settings;


/*This is the currently used setting for the CURRENT Playthrought*/
Settings currentSettings;

/*This will be the player's selected setting for the NEXT playthrough*/
//init with default settings
Settings appliedSettings = {.roundFee= ROUND_FEE, .prizeMoney= PRIZE_MONEY, .startingMoney= STARTING_MONEY}; 

//MARK: PROTOTYPES
void welcomePrompt();
void goodbyePrompt();
void howToPlay();
int rollDice();
void settingsMenu();


//MARK:PARAMAIN FUNCTIONS


void resetSettings() {
    //set all the values to default
    currentSettings.startingMoney = STARTING_MONEY;
    currentSettings.roundFee = ROUND_FEE;
    currentSettings.prizeMoney = PRIZE_MONEY;
}

//TODO: create setSettings for future custom settings

void playGame() {
    
    int die1, die2, choice;


    GAME_STATS:
    //Game stats
    printf("\n==============================================================================================\n");
    printf("Current money: %d                                      Round fee: %d\n", player.currentMoney, currentSettings.roundFee);
    printf("Prize to be had: %d\n", currentSettings.prizeMoney);
    printf("\n==============================================================================================\n");


    ROUND_MENU:
    choice = getInt("1-Roll dice?\n2-Go back to main menu\n=> ","Invalid choice\n");

    switch (choice) {
        case 1:
            //will exit switch case and go to gameplay
            break;
        case 2:
            return; //go back to main menu
            break;
        default:
            printf("Invalid choice\n");
            goto ROUND_MENU;
            break;
    }

    //ask player to roll dice at the cost of roundFee or quit -> main menu
    //if player runs out of money, then display you're too broke, and tell them to leave



    //GAMEPLAY
    if(player.currentMoney < currentSettings.roundFee) {
        printf("\n!!!!Insufficient funds!!!!\n\n");
        goto ROUND_MENU;
    }

    player.currentMoney -= currentSettings.roundFee;

    die1 = rollDice();
    die2 = rollDice();

    printf("Rolled dice!\n");
    //TODO: print a rolling prompt!
    printf("Die1: %d | Die2: %d\n", die1, die2);

    if(die1 == die2) {
        printf("You've got a pair!!!\nYou've won %d!\n", currentSettings.prizeMoney);
        player.currentMoney += currentSettings.prizeMoney;
    } else {
        printf("You've lost!\n");
    }

    goto GAME_STATS;
}



//MARK: MAIN_START
int main(int argc, char** arv) {
    srand(time(NULL));

    welcomePrompt();

    bool playedOnce = false; // will only become true after at least playing once
    MAIN_MENU:
    int choice = getInt("\n\n1-New game\n2-Continue\n3-How to play\n4-Settings\n5-Exit\n=> ", "Invalid choice!\n");

    switch (choice) {
        case 1://New game

            //apply desired settings to current
            currentSettings = appliedSettings;
            //reset player's money based on current settings 
            player.currentMoney = currentSettings.startingMoney;
            playGame();
            playedOnce = true;
            goto MAIN_MENU;
            break;

        case 2://Continue
            //do not apply any settings, keep the same for this playthrough
            if(playedOnce) {
                playGame();
            } else {
                printf("\nNo previous game has been found!!\n");
            }
            goto MAIN_MENU;
            break;

        case 3://How to play
            howToPlay();
            goto MAIN_MENU;
            break;

        case 4://Settings
            printf("To implement Settings later\n");
            //TODO: implement settingsMenu();
            goto MAIN_MENU;
            break;
        case 5:
            goto GAME_END;
            break;
        default:   
            printf("Invalid choice!\n");
            goto MAIN_MENU;
            break;
    }

    GAME_END:
    goodbyePrompt();
    
    return 0;
}

//MARK:MAIN_END







//MARK: DEFINITIONS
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
    
    printf("Press Enter to continue...");
    //asks for input and eats it
    inputDevour();
}



void goodbyePrompt() {
    printf("Thanks for playing!");
    fflush(stdout);
    sleep(1);
    printf("\r                     \r\nGoodbye!\n");
}


void howToPlay() {
    printf("\nHow to play:\n");
    printf("\n====================================================================================================\n");
    printf("The player is given a sum of money at each playthrough\n");
    printf("They can pay a fee (for example: 1$) to participate in a two dice rolling game\n");
    printf("where if they both land as the same value (PAIR) YOU WIN a certain amount of MONEY!\n");
    printf("BUT if not (ODD), you get NOTHING!\n");
    printf("====================================================================================================\n");
    printf("\n");
}


int rollDice() {
    return getRandInt(1,6);
}

void settingsMenu() {
    //to implement later
}