#ifndef BITBOARD_H
#define BITBOARD_H

#include <stdbool.h>
#include "types.h"

static inline Bitboard square_mask(Square sq)
{
    return 1ULL << sq;
}

static inline Bitboard rank_mask(Rank rank)
{
    return 0xFFULL << (rank * 8);
}

static inline bool get_bit(Bitboard bb, Square sq)
{
    return bb & square_mask(sq);
}

static inline void set_bit(Bitboard* bb, Square sq)
{
    *bb |= square_mask(sq);
}

static inline void clear_bit(Bitboard* bb, Square sq)
{
    *bb &= ~square_mask(sq);
}

static inline int count_bits(Bitboard bb)
{
    return __builtin_popcountll(bb);
}

static inline Square get_lsb(Bitboard bb)
{
    if(bb == 0)
    {
        return no_sq;
    }
    return (Square)__builtin_ctzll(bb);
}

static inline Square pop_lsb(Bitboard* bb)
{
    Square lsb = get_lsb(*bb);
    if(lsb != no_sq)
    {
        clear_bit(bb, lsb);
    }
    return lsb;
}

void print_bitboard(Bitboard bb);

#endif