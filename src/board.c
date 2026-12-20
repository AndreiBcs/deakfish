#include "board.h"
#include "bitboard.h"
#include <string.h>

void clear_board(Board *board)
{
    memset(board, 0, sizeof(Board));
}

void update_occupancy(Board *board)
{
    for(int color = 0; color < COLOR_COUNT; color++)
    {
        board->occupied[color] = 0;
        for(int piece_type = 0; piece_type < PIECE_TYPE_COUNT; piece_type++)
        {
            board->occupied[color] |= board->pieces[color][piece_type];
        }
    }
    board->all = board->occupied[WHITE] | board->occupied[BLACK];
}

void set_starting_position(Board *board)
{
    clear_board(board);

    board->pieces[WHITE][PAWN] = rank_mask(RANK_2);
    board->pieces[WHITE][ROOK] = square_mask(a1) | square_mask(h1);
    board->pieces[WHITE][KNIGHT] = square_mask(b1) | square_mask(g1);
    board->pieces[WHITE][BISHOP] = square_mask(c1) | square_mask(f1);
    board->pieces[WHITE][QUEEN] = square_mask(d1);
    board->pieces[WHITE][KING] = square_mask(e1);

    board->pieces[BLACK][PAWN] = rank_mask(RANK_7);
    board->pieces[BLACK][ROOK] = square_mask(a8) | square_mask(h8);
    board->pieces[BLACK][KNIGHT] = square_mask(b8) | square_mask(g8);
    board->pieces[BLACK][BISHOP] = square_mask(c8) | square_mask(f8);
    board->pieces[BLACK][QUEEN] = square_mask(d8);
    board->pieces[BLACK][KING] = square_mask(e8);

    update_occupancy(board);
}
