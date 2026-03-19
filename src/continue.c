#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

//for pressing enter
void enter() {
    printf("\033[0m");//original text color
    while (getchar() != '\n');
    printf("\nPress Enter to continue...\n");
    while (getchar() != '\n');
}

//congrats when puzzle is finished
void finished() {
    printf("\033[1;36m");//cyan text color
    printf("\n----------------------------------\n");
    printf("Congratulations!  \n");
    printf("The Sudoku puzzle has been solved! \n");
    printf("----------------------------------\n");
    enter();
}

//function to display the menu and handle choices
void display_menu() {
    printf("\033[2J\033[1;1H"); //deletes everything on screen
    printf("\033[1;36m");//cyan text color
    printf("Menu:\n");
    printf("\033[0m");//original text color
    printf("1. Continue the game\n");
    printf("2. Save your progress\n");
    printf("3. Quit (any unsaved progress will be lost)\n\n");
}

//reads the structure of sudoku from a file
void read_base(int (*sudok)[9], int **zero_count, int *left_to_use) {
    FILE *fptr=fopen("saved.txt", "r");
    if (fptr==NULL) {
        printf("ERROR! The file could not be oppened");
        exit(0);
    }
    char temp;
    //reads the structure from file
    for (int i=0; i<9; ++i) {
        for (int j=0; j<9; ++j) {
            //reads until file ends
            while((temp=fgetc(fptr))!=EOF) {
                if(isdigit(temp)) { //checks if the symbol is a number
                    sudok[i][j]=temp-'0';//turns the char to a digit and adds it to the 2D array
                    if(sudok[i][j]==0) (**zero_count)++;
                    for(int k=1;k<=9;++k) {
                        if(sudok[i][j]==k) {
                            (left_to_use[k-1])--;
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    fclose(fptr);
}

// Checks if the number is already used in the same row, column, or square
bool check(int a, int b, int (*sudok)[9]) {
    // Check row
    for (int j = 0; j < 9; ++j) {
        if (sudok[a][j] == sudok[a][b] && j != b) return false;
    }
    // Check column
    for (int i = 0; i < 9; ++i) {
        if (sudok[i][b] == sudok[a][b] && i != a) return false;
    }
    // Check 3x3 subgrid
    int row_start = a - a % 3;
    int col_start = b - b % 3;
    for (int i = row_start; i < row_start + 3; ++i) {
        for (int j = col_start; j < col_start + 3; ++j) {
            if (sudok[i][j] == sudok[a][b] && (i != a || j != b)) return false;
        }
    }
    return true; // If the number was not found
}

//finds zeros in the structure
bool solve (int (*sudok)[9]) {
    for (int i=0; i<9; ++i) {
        for (int j=0; j<9; ++j) {
            //finds empty spaces
            if(sudok[i][j]==0) {
                //checks with what number in the spot the sudoku can be solved
                for(int k=1; k<10; ++k) {
                    sudok[i][j]=k;
                    if (check(i,j,sudok) && solve(sudok)) return true; //if with the possible number the sudoku can be solved
                    sudok[i][j]=0; //backtracking
                }
                return false;
            }
        }
    }
    return true; //soved
}

//prints out the current sudoku board
void print_sudok (int (*sudok)[9], int *left_to_use) {
    printf("\033[2J\033[1;1H\033[0;36m"); //deletes everything on screen and blue text color (combined)
    
    // Print top border and column headers
    printf("-+-------+-------+-------+\n");
    printf(" | ");
    for (int i=0; i<9; ++i) { 
        printf("%d ", i+1);
        if ((i+1)%3==0 && i!=8) printf("| ");
    }
    printf("|"); //border
    printf("\033[1;36m \tStill not used:"); //cyan color and place for unused numbers (combined)
    printf("\033[0;36m\n-+-------+-------+-------+\n\033[0m");//blue color, border and original text color (combined)

    for (int i=0; i<9; ++i) { //rows
        printf("\033[0;36m%d| \033[0m",i+1); //blue text color, row header, original color (combined)
        
        for (int j=0; j<9; ++j) { //column
            if(sudok[i][j]==0) printf("_ "); //empty space
            else printf("%d ",sudok[i][j]); //filled space
            if ((j+1)%3==0) printf("\033[0;36m| \033[0m"); //cyan text color, border, original color (combined)
            if (j==8) printf("\033[1;36m \t%d:\033[0m %d",i+1, left_to_use[i]); //how many of each number is still left unused (combined)
        }
        printf("\n");
        if ((i + 1) % 3 == 0 && i != 8) printf("\033[0;36m-+-------+-------+-------+\n\033[0m");//blue color, border and original text color (combined)
    }
    printf("\033[0;36m-+-------+-------+-------+\n\033[0m");//blue color, border and original text color (combined)
}

//game process
void game(int (*player_sudok)[9], int *zero_count) {
    int solved_sudok[9][9];
    int left_to_use[9]={9, 9, 9, 9, 9, 9, 9, 9, 9};

    read_base(player_sudok,&zero_count,left_to_use); //reads saved sudoku board
    memcpy(solved_sudok, player_sudok, 9*9*sizeof(int));
    //solves the board to have the correct answer
    solve(solved_sudok);
    //game loop
    int row, col, val;
    bool game_over=false;
    do {
        print_sudok(player_sudok,left_to_use);
        printf("\nTo end game type: 0 0 0 ");
        printf("\nEnter your move (row col value): ");

        if (scanf("%d %d %d", &row, &col, &val)==3) { //checks if the input is 3 digits
            if (row == 0 && col == 0 && val == 0) { //ends the game
                game_over = true;
                break;
            }
            if (row >= 1 && row <= 9 && col >= 1 && col <= 9 && val >= 1 && val <= 9) {
                if (player_sudok[row-1][col-1]!=0) { //space is already filled
                    print_sudok(player_sudok,left_to_use);
                    printf("\033[0;35m");//purple text color
                    printf("\nThe space (%d, %d) is already filled.\n", row, col);
                    enter();
                } else if (solved_sudok[row-1][col-1]==val) { //the answer is correct
                    player_sudok[row-1][col-1] = val;
                    (*zero_count)--;
                    left_to_use[val-1]--;
                    print_sudok(player_sudok,left_to_use);
                    printf("\033[0;32m");//green text color
                    printf("\nThe input for space (%d, %d) was correct.\n", row, col);
                    enter();
                } else { //the answer is incorrect
                    print_sudok(player_sudok,left_to_use);
                    printf("\033[0;31m");//red text color
                    printf("\nThe input you tried (%d) in space (%d, %d) was incorrect.\n", val, row, col);
                    enter();
                }
            } else { //invalid input
                print_sudok(player_sudok,left_to_use);
                printf("\033[0;31m");//red text color
                printf("\nInvalid input. Please enter three numbers between 1 and 9.\n");
                enter();
            }
        } else { //invalid input
            print_sudok(player_sudok,left_to_use);
            printf("\033[0;31m");//red text color
            printf("\nInvalid input. Please enter three numbers between 1 and 9.\n");
            enter();
        }
        if(*zero_count==0) { //the whole puzzle is solved
            print_sudok(player_sudok,left_to_use);
            printf("\033[1;36m");//cyan text color
            printf("\n----------------------------------\n");
            printf("Congratulations!  \n");
            printf("The Sudoku puzzle has been solved! \n");
            printf("----------------------------------");
            while (getchar() != '\n');
            break;
        }
    }while(!game_over);
}

//prints out the solved sudoku to file
void save (int (*sudok)[9]) {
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

//main function to which we jump from main code file
void continue_game() {
    int player_sudok[9][9], zero_count=0;

    game(player_sudok,&zero_count);
    //when finishing
    bool game_over=false;
    int choice;
    do{
        display_menu();
        char input[5];
        printf("Enter Your choice: ");
        scanf("%s", input);
        //checks if the input is a single-digit number
        if (strlen(input) == 1 && isdigit(input[0])) {
            choice = input[0] - '0';//converts the input to a digit
            
            switch (choice) {
                //continiue
                case 1: save(player_sudok); game(player_sudok,&zero_count); break;
                //save the game
                case 2: {
                    if(zero_count==0) { //when puzzle is complete
                        printf("\nThis Sudoku puzzle is already solved! No need to save it.\n");
                        enter();
                    } else { //game saved
                        save(player_sudok);
                        printf("\033[2J\033[1;1H"); //deletes everything on screen
                        printf("\033[1;36m");//cyan text color
                        printf("Game was saved successfully.\n");
                        enter();
                    }
                    break; }
                //quit
                case 3: game_over=true; break;
                default: {
                    printf("\033[0;31mInvalid choice. Please try again.\n");// Red text color for error
                    enter();
                    break;
                }
            }
        } else { //invalid input
            printf("\033[0;31m"); // Red text color for error
            printf("Invalid choice. Please enter a single-digit number.\n");
            enter();
        }
    }while (!game_over);
    
    if(zero_count==0) { //when the puzzle is solved, the content of the file is removed
        FILE *file = fopen("saved.txt", "w");
        fclose(file);
    }
}
