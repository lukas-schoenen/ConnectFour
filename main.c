#include <stdio.h>
#include <stdlib.h>

#include "Game.h"
#include "Input.h"

#define ROWS 6
#define COLS 8

int main() {
    int column;
    int running = 1;
    Board board = init_board(ROWS, COLS);

    while(running) {
        system("clear"); // TODO: Windows

        print_board(board);
        printf("Enter a column number: ");
        int column = get_int_from_user();
        printf("column = %d\n", column);
        add_token(&board, column);

        change_color(&board);

        int check_result = check(board);

        switch (check_result)
        {
        case 1:
            system("clear"); // TODO: Windows
            print_board(board);
            printf("Red won.\n");
            running = 0;
            break;
        case 2:
            system("clear"); // TODO: Windows
            print_board(board);
            printf("Yellow won.\n");
            running = 0;
            break;
        default:
            break;
        }
    } 

    return 0;
}