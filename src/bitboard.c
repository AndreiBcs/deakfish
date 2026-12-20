#include <stdio.h>
#include "bitboard.h"

void print_bitboard(Bitboard bb)
{
    for (int rank = 0; rank < 8; rank++) 
    {
        for (int file = 0; file < 8; file++) 
        {
            int square = rank * 8 + file;

            if (get_bit(bb, square)) 
            {
                printf("1 ");
            } 
            else
            {
                printf(". ");
            }
        }
        printf("\n");
    }
    printf("\n");
}
