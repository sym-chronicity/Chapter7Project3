/*
 *
 * Code File Name: Chapter7Exercise3.cpp
 *
 * Programmer: Avery Ayers
 *
 * Due Date: 5/10/2026
 *
 * Requirements: Create a tic-tac-toe simulation
 */


//////////////////// PSEUDOCODE //////////////////// 
/*
 * Greet user, and tell them how to use the program
 * Create an empty 3x3 char array for the game board
 * Loop through player's turns until the game concludes
 *     each time a player takes their turn evaluate the
 *         game board by checking the three horizontal
 *         rows, the three vertical rows, and the two
 *         possible corner win conditions.
 * The 8 winning states:
 * x was picked arbitrarily x can be swapped for o. The
 * other players moves won't be included in this enumeration
 * state 1:
 *  X - -
 *  x - -
 *  X - - 
 * state 2:
 *  - x -
 *  - x -
 *  - x -
 * state 3:
 * - - x
 * - - x
 * - - x
 * state 4:
 * x x x
 * - - -
 * - - -
 * state 5:
 * - - -
 * x x x
 * - - -
 * state 6:
 * - - -
 * - - -
 * x x x
 * state 7:
 * x - -
 * - x -
 * - - x
 * state 8:
 * - - x
 * - x -
 * x - -
 */

#include <iostream>

const int GRID_SIZE = 3;

void render_grid(char grid[GRID_SIZE][GRID_SIZE]) {
    for(int i = 0; i < GRID_SIZE; i++) {
        for(char j : grid[i]) {
            std::cout << j;
        }
        std::cout << '\n';
    }
}

bool check_row(char grid[GRID_SIZE][GRID_SIZE], int row_num) {
    if(!(grid[row_num][0] == 'o' || grid[row_num][0] == 'x')) {
        return false;
    }
    char ch = grid[row_num][0];
        for(char j : grid[row_num]){
            if(!(j == ch)) {
                return false;
            }
        }
    return true;
}

bool check_column(char grid[GRID_SIZE][GRID_SIZE], int col_num) {
    if(!(grid[0][col_num] == 'x' || grid[0][col_num] == 'o')) {
            return false;
    }
    // Once we know our character we have to check for it later
    // Otherwise a row of 'x' 'o' 'x' would be considered valid
    char ch = grid[0][col_num];
    for(int i = 0; i < GRID_SIZE; i++) {
        if(!(grid[i][col_num] == ch)) {
            return false;
        }
    }
    return true;
}

bool check_diagonal(char grid[GRID_SIZE][GRID_SIZE]) {

    if (grid[0][0] == 'x' || grid[0][0] == 'o') {
        // Once we know the character we need to check for it each time
        char ch = grid[0][0];
        for (int i = 1; i < GRID_SIZE; i++) {
            if (grid[i][i] != ch) return false;

        }
        return true;
    }

    /* Both of these are very similar and might otherwise be a function
     * but their matrix traversal is different so I split them for convenience
     */
    if (grid[GRID_SIZE-1][0] == 'x' || grid[GRID_SIZE-1][0] == 'o') {

        char ch = grid[GRID_SIZE-1][0];

        for (int i = 1; i < GRID_SIZE; i++) {
            if (grid[(GRID_SIZE-1)-i][i] != ch) return false;

        }
        return true;
    }
    return false;
}

bool check_grid(char grid[GRID_SIZE][GRID_SIZE]) {

    // check for win state 1-3
    for(int i = 0; i < GRID_SIZE; i++) {
        if(check_row(grid, i) == true){
            return true;
        }
    }
    // check for win states 4-6
    for(int j = 0; j < GRID_SIZE; j++) {
        if(check_column(grid, j) == true){
            return true;
        }
    }
    // check for win states 7 and 8
    if (check_diagonal(grid) == true) {
        return true;
    }
    return false;
}

int main() {
    char grid[GRID_SIZE][GRID_SIZE] = {
        {'-', '-', '-'},
        {'-', '-', '-'},
        {'-', '-', '-'}
    };
    std::cout << "Welcome to tic-tac-toe" << '\n';
    render_grid(grid);
    std::cout << "Above this message is the grid, player 1 "
              << "please choose where to place your x" << '\n';
    std::cout << "Please enter the row first and then the column.\n"
              << "row 1 column 1 for example would be directly in the middle"
              << " as shown below.\n";
    grid[1][1] = 'x';
    render_grid(grid);
    grid[1][1] = '-';
    bool complete = false;
    bool ontop = false;
    int i = 0;
    // either x or o
    char symbol = 'x';
    do{
        if(i > 0) {
            if(i % 2 == 0) {
                std::cout << "Player 1, please make your choice" << '\n';
                symbol = 'x';
            } else {
                std::cout << "Player 2, please make your choice" << '\n';
                symbol = 'o';
            }
        }
        int row = -1;
        int column = -1;
        do {
            ontop = false;
            std::cin >> row;
            std::cout << "You have selected row " << row << "\n Please enter your column\n";
            std::cin >> column;
            std::cout << "You have selected row " << row << " column " << column << '\n';

            if(grid[row-1][column-1] == 'x' || grid[row-1][column-1] == 'o') {
                ontop = true;
            }

        } while((row > GRID_SIZE && column > GRID_SIZE && column < 0 && row < 0) || ontop == true);
        grid[row-1][column-1] = symbol;
        std::cout << "The board is now: \n";
        render_grid(grid);
        complete = check_grid(grid);
        i++;
        if(i == 9) {
            std::cout << "Tie game!";
            return 0;
        }
    }while(complete == false);
    if(i % 2 == 1) {
        std::cout << "Congratulations player 1, you have won!\n";
    } else {
        std::cout << "Congratulations player 2, you have won!\n";
    }
    return 0;
}