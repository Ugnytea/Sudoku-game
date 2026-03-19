#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

//function to display the menu and handle choices
void display_error() {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("\033[1;36m");//bold cyan text color
    printf("Failed to generate a unique board for your chosen difficulty.\n\n");
    printf("\033[0m");//original text color
    printf("Would you like to try again with choosing the difficulty (1) or go back to menu (2)?");
}

//clears the screen and waits for the user to press Enter
void clear_and_wait(const char *message) {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("%s\n", message);
    while (getchar() != '\n');
    printf("\nPress Enter to continue...\n");
    while (getchar() != '\n');
}

//gets the players input on what level he wants to play
void get_level (int *level_choice, int *remove) {
    bool valid=false;
    do {
        printf("\033[2J\033[1;1H"); //deletes everything on screen
        printf("Select difficulty level (1-easy, 2-medium, 3-hard, 4-expert): ");
        char input[5];
        scanf("%s", input);
        if (strlen(input) == 1 && isdigit(input[0])) {
            (*level_choice) = input[0] - '0';
            switch ((*level_choice)) {
                case 1: (*remove) = 41 + rand() % 6; valid = true; break;
                case 2: (*remove) = 47 + rand() % 5; valid = true; break;
                case 3: (*remove) = 52 + rand() % 4; valid = true; break;
                case 4: (*remove) = 56 + rand() % 9; valid = true; break;
                default: clear_and_wait("Invalid choice. Please try again.");
            }
        } else clear_and_wait("Invalid choice. Please try again.");
    } while(!valid);
} 

//checks if the number is already used in the same row, column, square
bool check_new(int a, int b, int (*sudok)[9]) {
    //checks row and colomn
    for (int j=0; j<9; ++j) {
        if((sudok[a][j]==sudok[a][b] && j!=b) || (sudok[j][b]==sudok[a][b] && j!=a) ) return false;
    }

    //checks square
    int row_start=a-a%3;
    int col_start=b-b%3;
    for (int i=row_start; i<row_start+3; ++i) {
        for (int j=col_start; j<col_start+3; ++j) {
            if(sudok[i][j]==sudok[a][b] && i!=a && j!=b) return false;
        }
    }
    return true; //if the number was not found
}

//generates fully filled out sudoku board
bool generate_sudoku (int (*sudok)[9]) {
    for(int i=0; i<9; ++i) {
        for(int j=0; j<9; j++) {
            if(sudok[i][j]==0){
                int numbers[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
                //shuffle numbers array
                for (int k=8; k>0; --k) {
                    int r=rand()%(k+1);
                    int temp=numbers[k];
                    numbers[k]=numbers[r];
                    numbers[r]=temp;
                }
                //tries each number in the shuffeled order
                for(int k=0; k<9; ++k){
                    sudok[i][j]=numbers[k];
                    if(check_new(i,j,sudok) && generate_sudoku(sudok)) return true; //checks if the digit hasn't been used in the row, column or square the number is 
                    sudok[i][j]=0; //backtracking
                }
                return false; //no valid number found
            }
        }
    }
    return true; //board is filled
}

//finds zeros in the structure
bool find_zero(int (*sudok)[9], int *count_solutions) {
    for (int i=0; i<9; ++i) {
        for (int j=0; j<9; ++j) {
            // finds empty spaces
            if (sudok[i][j]==0) {
                // checks with what number in the spot the sudoku can be solved
                for (int k=1; k<=9; ++k) {
                    sudok[i][j]=k;
                    if (check_new(i, j, sudok) && find_zero(sudok, count_solutions)) {
                        if (*count_solutions>1) { //if more than one number is found for this space
                            sudok[i][j]=0;
                            return false; // multiple solutions found
                        }
                    }
                    sudok[i][j]=0; // backtracking
                }
                return false;//no solution is found
            }
        }
    }
    (*count_solutions)++; //if only one solution is found
    return true; // solved
}

//checks if there is only one solution
bool is_unique(int (*sudok)[9]) {
    int count_solutions=0;
    int sudok_copy[9][9];
    memcpy(sudok_copy, sudok, 9*9*sizeof(int)); // Create a copy of the board
    find_zero(sudok_copy, &count_solutions); // counts how many solutions there are
    return count_solutions==1; // returns true if count_solutions == 1, false if 0 or more than 1
}

//removes random numbers from the filled out grid
bool remove_from_board(int (*sudok)[9], int remove) {
    int attempts=0;
    while(remove>0 && attempts<150) {
        //picks random number from the board
        int r1=rand()%9;
        int r2=rand()%9;
        if(sudok[r1][r2]!=0) {
            int backup=sudok[r1][r2];
            sudok[r1][r2]=0;
            //checks if after removing the number the sudoku still has only one solution
            if (!is_unique(sudok)) {
                sudok[r1][r2]=backup; //if it has more than one solution, the number gets reset
            } else remove--;
            attempts++;
        }
    }
    return remove==0;
}

//prints out the solved sudoku to file
void save_board (int (*sudok)[9]) {
    FILE *fptr=fopen("saved.txt","w");
    if(fptr==NULL) {
        printf("ERROR! The file could not be created.");
        exit(0);
    }
    for (int i=0; i<9; ++i) {
        for (int j=0; j<9; ++j) {
            fprintf(fptr,"%d ",sudok[i][j]);
        }
        fprintf(fptr,"\n");
    } 
    fclose(fptr);
}

//game proccess
bool new_game_generator() {
    int sudok[9][9]={0}, level_choice, num_remove;
    srand(time(NULL));
    //get the difficulty level from the user
    get_level(&level_choice, &num_remove);
    
    time_t start_time=time(NULL); //record the start time
    const int max_duration=30; //maximum duration in seconds (30 seconds)
    while (difftime(time(NULL), start_time) <= max_duration) {        
        memset(sudok, 0, sizeof(sudok)); //initialize the board to zero
        //generates a filled Sudoku board, removes cells and checks if it's still unique
        if (generate_sudoku(sudok) && remove_from_board(sudok, num_remove) && is_unique(sudok)) {
            save_board(sudok); //print the puzzle to a file
            return true;
        }
    }
    return false;
}

bool new_game() {
    bool game_ready=false;
    do{
        if(!new_game_generator()) {
            display_error();
            char input[5];
            printf("\nEnter Your choice (number): ");
            scanf("%s", input);
            if (strlen(input)==1 && isdigit(input[0])) { //checks if the input is a number and is a single digit
                int choice=input[0]-'0';
                if (choice==1) continue; //retry
                else if (choice==2) {
                    clear_and_wait("Returning to menu...");//return to menu
                    game_ready=false;
                    break;
                } else clear_and_wait("Invalid choice. Please try again.");
            } else clear_and_wait("Invalid input. Please enter a number.");
        } else game_ready=true; //sudoku board was successfully generated
    } while(!game_ready);
    return game_ready;
}