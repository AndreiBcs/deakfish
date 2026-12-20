#ifndef BOARD_H
#define BOARD_H

#include "types.h"

typedef struct 
{
    Bitboard pieces[COLOR_COUNT][PIECE_TYPE_COUNT]; 
    Bitboard occupied[COLOR_COUNT]; 
    Bitboard all;
} Board;

void clear_board(Board* board);
void update_occupancy(Board* board);
void set_starting_position(Board* board);

#endif