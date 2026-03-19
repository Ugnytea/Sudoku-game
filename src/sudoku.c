#include "menu.h"
#include "continue.h"
#include "new.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
    display_welcome();
    int choice;
    char input[5];

    do {
        menu();
        scanf("%s", input);

        //checks if the input is a number and is a single digit
        if (strlen(input) == 1 && isdigit(input[0])) {
            choice = input[0] - '0';//converts the input to a digit
            
            switch (choice) { // checks what action the player wants to do
                case 1: rules(); break;
                case 2: { //continue previous game
                    FILE *fptr=fopen("saved.txt", "r");
                    int simbol;
                    if (fptr && (fscanf(fptr, "%d", &simbol)==1)) { //saved game found
                        clear_message("Continuing previous game...");
                        continue_game();
                    } else clear_message("No saved file was found. Returning to menu...");
                    break;
                }
                case 3: { //start a new game
                    FILE *fptr=fopen("saved.txt", "r");
                    int simbol;
                    if (!fptr || (fscanf(fptr, "%d", &simbol)!=1)) { //no saved game found
                        if (fptr) fclose(fptr); // Close if file was opened
                        clear_message("Starting a new game...");
                        if(new_game()) continue_game(); //if the board was generated succsessfully
                        else break; //if player decided just to return to menu
                    } else { //saved file exists
                        fclose(fptr);
                        new_game_warning();
                        scanf("%s", input);

                        if (strlen(input)==1 && isdigit(input[0])) {
                            int sub_choice=input[0]-'0';
                            
                            if (sub_choice==1) { //start new game and lose previous game
                                clear_message("Starting a new game...");
                                if(new_game()) continue_game(); //if the board was generated succsessfully
                                else break; //if player decided just to return to menu
                            } 
                            else if (sub_choice==2) clear_message("Keeping saved game. Returning to menu...");//keep saved game, return to menu
                            else clear_message("Invalid choice. Returning to menu...");
                        }
                    }
                    break;
                }
                case 4: display_farewell(); break; //exit
                default: clear_message("Invalid choice. Please try again.");
            }
        }
        else clear_message("Invalid input. Please enter a number between 1 and 4.");
    } while (choice!=4);
    return 0;
}