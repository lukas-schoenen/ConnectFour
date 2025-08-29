#include <stdio.h>
#include <stdlib.h>
#include "Game.h"

#define BLACK  "\xE2\x9A\xAB"
#define RED    "\xF0\x9F\x94\xB4"
#define YELLOW "\xF0\x9F\x9F\xA1"

Board init_board(const int rows, const int cols) {
    Board board;
    board.rows = rows;
    board.cols = cols;
    board.curr_color = 'y';
    board.tokens = malloc(sizeof *board.tokens * rows * cols);
    if (board.tokens == NULL) {
        perror("Memory allocation failed in init_board.");
        exit(EXIT_FAILURE);
    } 
    for (int i = 0; i < rows * cols; ++i) {
        board.tokens[i] = 'b';
    }
    return board;
}

// TODO: FREE BOARD

void add_token(Board* board , const int column) {
    if (!(board->curr_color == 'r' || board->curr_color =='y')) {
        fprintf(stderr, "Error in add_token: Only the colors \'r\' and \'y\' are allowed.");
        exit(EXIT_FAILURE);
    }
    for (int r = board->rows - 1; r >= 0 ; --r) {
        if (board->tokens[r * board->cols + column] == 'b') {
            board->tokens[r * board->cols + column] = board->curr_color;
            break;
        }
    }
}

void print_board(const Board _board) {
    for (int r = 0; r < _board.rows; ++r) {
        for (int c = 0; c < _board.cols; ++c) {
            int index = r * _board.cols + c;
            switch (_board.tokens[index])
            {
            case 'b':
                printf(BLACK);
                printf(" ");
                break;
            case 'r':
                printf(RED);
                printf(" ");
                break;
            case 'y':
                printf(YELLOW);
                printf(" ");
                break;
            default:
                fprintf(stderr, "Error in print_board: Only the colors \'r\' and \'y\' are allowed.");
                exit(EXIT_FAILURE);
                break;
            }
        }
        printf("\n");
    }
}

void change_color(Board* board){
    switch (board->curr_color)
    {
    case 'r':
        board->curr_color = 'y';
        break;
    case 'y':
        board->curr_color = 'r';
        break;
    default:
        fprintf(stderr, "Error in change_color: Only the colors \'r\' and \'y\' are allowed.");
        exit(EXIT_FAILURE);
    }
}

int check(const Board board) {
    // 0 -> no winner
    // 1 -> red wins
    // 2 -> yellow wins
    int result;
    result = check_vertical(board);
    if (result != 0) {
        return result;
    }
    result = check_horizontal(board);
    if (result != 0) {
        return result;
    }
    result = check_ne_to_sw(board);
    if (result != 0) {
        return result;
    }
    result = check_nw_to_se(board);
    return result;
}

int check_vertical(const Board board) {
    // 0 -> no winner
    // 1 -> red wins
    // 2 -> yellow wins
    for (int r = 0; r < board.rows; ++r) {
        for (int c = 0; c <= board.cols - 4; ++c) {
            if (board.tokens[r * board.cols + c] == 'r' &&
                board.tokens[r * board.cols + c + 1] == 'r' &&  
                board.tokens[r * board.cols + c + 2] == 'r' &&  
                board.tokens[r * board.cols + c + 3] == 'r') {
                    return 1;
                }
            if (board.tokens[r * board.cols + c] == 'y' &&
                board.tokens[r * board.cols + c + 1] == 'y' &&  
                board.tokens[r * board.cols + c + 2] == 'y' &&  
                board.tokens[r * board.cols + c + 3] == 'y') {
                    return 2;
                }
        }    
    }
    return 0;
}

int check_horizontal(const Board board) {
    // 0 -> no winner
    // 1 -> red wins
    // 2 -> yellow wins
    for (int r = 0; r <= board.rows - 4; ++r) {
        for (int c = 0; c < board.cols; ++c) {
            if (board.tokens[r * board.cols + c] == 'r' &&
                board.tokens[(r + 1) * board.cols + c] == 'r' &&  
                board.tokens[(r + 2) * board.cols + c] == 'r' &&  
                board.tokens[(r + 3) * board.cols + c] == 'r') {
                    return 1;
                }
            if (board.tokens[r * board.cols + c] == 'y' &&
                board.tokens[(r + 1) * board.cols + c] == 'y' &&  
                board.tokens[(r + 2) * board.cols + c] == 'y' &&  
                board.tokens[(r + 3) * board.cols + c] == 'y') {
                    return 2;
                }
        }    
    }
    return 0;
}

int check_ne_to_sw(const Board board) {
    // 0 -> no winner
    // 1 -> red wins
    // 2 -> yellow wins
    for (int r = 0; r <= board.rows - 4; ++r) {
        for (int c = 0; c < board.cols - 4; ++c) {
            if (board.tokens[r * board.cols + c] == 'r' &&
                board.tokens[(r + 1) * board.cols + c + 1] == 'r' &&  
                board.tokens[(r + 2) * board.cols + c + 2] == 'r' &&  
                board.tokens[(r + 3) * board.cols + c + 3] == 'r') {
                    return 1;
                }
            if (board.tokens[r * board.cols + c] == 'y' &&
                board.tokens[(r + 1) * board.cols + c + 1] == 'y' &&  
                board.tokens[(r + 2) * board.cols + c + 2] == 'y' &&  
                board.tokens[(r + 3) * board.cols + c + 3] == 'y') {
                    return 2;
                }
        }    
    }
    return 0;
}

int check_nw_to_se(const Board board) {
    // 0 -> no winner
    // 1 -> red wins
    // 2 -> yellow wins
    for (int r = 0; r <= board.rows - 4; ++r) {
        for (int c = 3; c < board.cols; ++c) {
            if (board.tokens[r * board.cols + c] == 'r' &&
                board.tokens[(r + 1) * board.cols + c - 1] == 'r' &&  
                board.tokens[(r + 2) * board.cols + c - 2] == 'r' &&  
                board.tokens[(r + 3) * board.cols + c - 3] == 'r') {
                    return 1;
                }
            if (board.tokens[r * board.cols + c] == 'y' &&
                board.tokens[(r + 1) * board.cols + c - 1] == 'y' &&  
                board.tokens[(r + 2) * board.cols + c - 2] == 'y' &&  
                board.tokens[(r + 3) * board.cols + c - 3] == 'y') {
                    return 2;
                }
        }    
    }
    return 0;
}