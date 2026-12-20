#include "bitboard.h"
#include "board.h" 

int main(void)
{
    Board board;
    set_starting_position(&board);

    print_bitboard(board.all);

    return 0;
}