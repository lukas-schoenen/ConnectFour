#ifndef GAME_H
#define GAMEE_H

typedef struct {
    int rows;
    int cols;
    char curr_color;
    char* tokens;
} Board;

Board init_board(const int rows, const int columns);

void add_token(Board* board , const int column);

void print_board(const Board board);

void change_color(Board* board);

int check(const Board board);

int check_vertical(const Board board);

int check_horizontal(const Board board);

int check_ne_to_sw(const Board board);

int check_nw_to_se(const Board board);


#endif // GAME_H