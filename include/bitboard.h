#ifndef BITBOARD_H
#define BITBOARD_H

#include <stddef.h>
#include <stdint.h>
#include "types.h"

extern const char *square_to_coordinates[64];

typedef enum
{
    MOVED, NOT_MOVED
} MoveStatus;

extern int pawnMoves;
extern int pawnAttacks[2];
extern int knightMoves[8];
extern int bishopMoves[4];
extern int rookMoves[4];
extern int queenMoves[8];
extern int kingMoves[8];

typedef enum
{
    PROMOTION_NONE,
    PROMOTION_QUEEN,
    PROMOTION_ROOK,
    PROMOTION_BISHOP,
    PROMOTION_KNIGHT
} PromotionType;

typedef struct
{
    uint8_t from;
    uint8_t to;
    uint8_t promotion;
} Move;

extern Bitboard* whitePawns;
extern Bitboard* whiteKnights;
extern Bitboard* whiteBishops;
extern Bitboard* whiteRooks;
extern Bitboard* whiteQueens;
extern Bitboard* whiteKing;

extern Bitboard* blackPawns;
extern Bitboard* blackKnights;
extern Bitboard* blackBishops;
extern Bitboard* blackRooks;
extern Bitboard* blackQueens;
extern Bitboard* blackKing;

extern Bitboard* whiteKingAndRooks;
extern Bitboard* blackKingAndRooks;
extern Bitboard* whitePieces;
extern Bitboard* blackPieces;
extern Bitboard* allPieces;

typedef struct 
{
    Bitboard pieces[2][6]; // [color][piece_type]
    Bitboard occupied[2]; // [color]
    Bitboard all;
} Board;

#define get_bit(bb, sq) ((*(bb)) & (1ULL << (sq)))
#define set_bit(bb, sq) ((*(bb)) |= (1ULL << (sq)))
#define pop_bit(bb, sq) ((*(bb)) &= ~(1ULL << (sq)))
#define count_bits(bb) (__builtin_popcountll(*(bb)))

void printBitboard(Bitboard* bb);
void initBitboards();
size_t generatePseudoLegalMoves(int color, Move *moves, size_t capacity);

#endif