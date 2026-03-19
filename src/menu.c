#include <stdio.h>
#include <stdlib.h>

//function to display the welcome message and rules
void display_welcome() {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("\033[1;36m");//bold cyan text color
    printf("--------------------------------------------------\n");
    printf("\t\tWelcome to SUDOKU!\n");
    printf("--------------------------------------------------\n\n");
    printf("\033[0m");//original text color

    printf("\nPress Enter to continue...\n");
    while (getchar() != '\n');
}

//display the rules of the game
void rules() {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("\033[1;36m");//bold cyan text color
    printf("Rules:\n");
    printf("\033[0m");//original text color
    printf("1. Each row must contain the numbers from 1 to 9, without repetitions.\n");
    printf("2. Each column must contain the numbers from 1 to 9, without repetitions.\n");
    printf("3. The digits can only occur once per block (nonet).\n");
    printf("4. The sum of every single row, column, and nonet must equal 45. (1+2+3+4+5+6+7+8+9=45)\n");
    printf("5. Guessing is not allowed.\n");
    printf("6. To end the round, type \"0 0 0\" (zero).\n");

    while (getchar() != '\n');
    printf("\nPress Enter to go back...\n");
    while (getchar() != '\n');
}

//function to display the menu and handle choices
void menu() {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("\033[1;36m");//bold cyan text color
    printf("Menu:\n");
    printf("\033[0m");//original text color
    printf("1. Game rules\n");
    printf("2. Continue previous game\n");
    printf("3. New game\n"); 
    printf("4. Quit\n\n");
    printf("Enter Your choice (number): ");
}

//displays the warning about losing previous game progress
void new_game_warning() {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("\033[1;36m");//bold cyan text color
    printf("A previous game is unfinished. Would you like to start a new game? The previous game progress will be lost.\n");
    printf("\033[0m");//original text color
    printf("Yes (1) / No (2).\n");
}

// Clears the screen and waits for the user to press Enter
void clear_message(const char *message) {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("%s\n", message);
    while (getchar() != '\n');
    printf("\nPress Enter to continue...\n");
    while (getchar() != '\n');
}

//function to display the welcome message and rules
void display_farewell() {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("\033[1;36m");//bold cyan text color
    printf("-----------------------------------------------\n");
    printf("\t\tQuiting SUDOKU!\n");
    printf("-----------------------------------------------\n\n");
    printf("\033[0m");//original text color
    while (getchar() != '\n');
    while (getchar() != '\n');
}