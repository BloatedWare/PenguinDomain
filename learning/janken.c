#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "myUtils.h"

#define NORMAL_AMOUNT_OF_ROUNDS 20

enum Choice {
    INVALID_CHOICE = -1,
    ROCK,
    PAPER,
    SCISSORS
};

enum Result {
    LOSE,
    TIE,
    WIN
};

//MARK:PROTOTYPES
enum Result getResult(enum Choice yourChoice, enum Choice computerChoice);
enum Choice getChoice();




//MARK: MAIN_START
int main(int argc, char** argv) {

    srand(time(NULL));//generate seed

    int menuChoice = -1;
    int yourScore = 0, computerScore = 0;
    int numberOfRounds = 0;//TODO LATER
    int roundCounter = 0;

    MENU_SELECTION:
    menuChoice = getInt("1-Play.\n2-Exit game.\n-> ", "Please enter a valid whole number!\n\n");

    switch (menuChoice) {
        case 1:
            //game starts
            break;
        case 2:
            goto GAME_END;
            break;
        default:
            printf("Invalid choice!\n\n");
            goto MENU_SELECTION;
            break;
    }

    //GAME SETTINGS (number of rounds)
    while(1) {
        char* userConfirmation = NULL;
        numberOfRounds = getInt("Enter number of (rounds > 0): ", "Please enter a valid whole number!\n");
        if(numberOfRounds <= 0) {
            printf("Number of rounds MUST be STRICTLY POSITIVE!!\n");
            continue;
        } else if(numberOfRounds > NORMAL_AMOUNT_OF_ROUNDS) {

            printf("isn't that too much ?\n");

            //confirmation prompt
            while(1) {
                userConfirmation = getString("Are you sure (Y/n): ");

                //block longer than 1 character confirmations
                if(strlen(userConfirmation) != 1) {
                    printf("Invalid choice!\n");
                    free(userConfirmation);
                    continue;
                } 

                //check if confirmation is (Y/n)
                switch (tolower(*userConfirmation)) {
                    case 'y':
                        //LET IT GOOOOO
                        free(userConfirmation);
                        //reaches the outer break to proceed to game
                        break;
                    case 'n':
                        //almost caused a memory leak
                        free(userConfirmation);
                        goto MENU_SELECTION;
                        break;
                    default:
                        free(userConfirmation);
                        printf("Invalid choice!\n");
                        continue;//ask again for user confirmation
                        break;
                }

                //only reaches here when confirmation is Yes
                break;
            }
        }
        break;
        //proceed to game

    }
    

    //GAME_START
    roundCounter = 1;

    while (numberOfRounds > 0) {
        enum Choice yourChoice;
        printf("\n\nRound%d\n\n", roundCounter);
        //get user choice
        
        while(1) {
            yourChoice = getChoice();
            if(yourChoice == INVALID_CHOICE) {
                printf("\nInvalid choice!\n");
                continue;
            }
            break;
        }
        
        //get result
        enum Choice computerChoice = (enum Choice)(rand() % 3); //generate computer choice
        enum Result outcome = getResult(yourChoice, computerChoice);
        printf("Computer chose: %s\n", (computerChoice == ROCK)? "ROCK" : (computerChoice == PAPER)? "PAPER" : "SCISSORS");
        printf("Result: %s!\n", (outcome == WIN)? (++yourScore, "YOU WIN") : (outcome == TIE)? "YOU TIED" : (++computerScore, "YOU LOSE"));
        
        ++roundCounter;
        --numberOfRounds;
    }

    //ANNOUNCE RESULT;
    printf("Scores\n");
    printf("==================================================================================\n");
    printf("You:                                                        Computer:\n");
    printf(" %d                                                           %d\n", yourScore, computerScore);
    printf("RESULT: %s\n", (yourScore > computerScore)? "YOU WON!!!" : (yourScore == computerScore)? "YOU TIED :/" : "YOU LOST :c!!!");
    
    printf("\n\nPlay again?\n");
    
    //RESET scores/counter
    roundCounter = yourScore = computerScore = 0;

    goto MENU_SELECTION;
    

    GAME_END:
    printf("\n\nThanks for playing.\nGoodbye!\n");

    return 0;
}
//MARK: MAIN_END







//MARK: DEFINTION
enum Result getResult(enum Choice yourChoice, enum Choice computerChoice) {
    if(yourChoice == computerChoice) return TIE;
    if((yourChoice == ROCK && computerChoice == SCISSORS) || (yourChoice == SCISSORS && computerChoice == PAPER) || (yourChoice == PAPER && computerChoice == ROCK)) return WIN;
    return LOSE;
}

enum Choice getChoice() {
    char *input = NULL;
    enum Choice yourChoice;
    while (1) {
        input = getString("\nOptions\n\n(R/r)ock\n(P/p)aper\n(S/s)cissors\n\nyour choice: ");
        if( strlen(input) == 1)  {
            break;
        } 
        printf("Invalid input!\n");
        //REMEMBER TO FREE if will overwritten!!
        free(input);
    }

    switch (tolower(*input)) {
        case 'r':
            yourChoice = ROCK;
            break;
        case 'p':
            yourChoice = PAPER;
            break;
        case 's':
            yourChoice = SCISSORS;
            break;
        default:
            yourChoice = INVALID_CHOICE;
            break;

    }

    //REMEMBER TO FREE getString's string if DONE!!!
    free(input);

    return yourChoice;
}