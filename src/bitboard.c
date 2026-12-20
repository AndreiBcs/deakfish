#include <stdio.h>
#include "bitboard.h"

int pawnMoves = 8;
int pawnAttacks[2] = {7, 9};
int knightMoves[8] = {6, 10, 15, 17, -6, -10, -15, -17};
int bishopMoves[4] = {7, 9, -7, -9};
int rookMoves[4] = {8, -8, 1, -1};
int queenMoves[8] = {7, 9, -7, -9, 8, -8, 1, -1};
int kingMoves[8] = {7, 9, -7, -9, 8, -8, 1, -1};

const char *square_to_coordinates[64] = {
    "a8","b8","c8","d8","e8","f8","g8","h8",
    "a7","b7","c7","d7","e7","f7","g7","h7",
    "a6","b6","c6","d6","e6","f6","g6","h6",
    "a5","b5","c5","d5","e5","f5","g5","h5",
    "a4","b4","c4","d4","e4","f4","g4","h4",
    "a3","b3","c3","d3","e3","f3","g3","h3",
    "a2","b2","c2","d2","e2","f2","g2","h2",
    "a1","b1","c1","d1","e1","f1","g1","h1"
};

static Bitboard wPawns;
static Bitboard wKnights;
static Bitboard wBishops;
static Bitboard wRooks;
static Bitboard wQueens;
static Bitboard wKing;
static Bitboard bPawns;
static Bitboard bKnights;
static Bitboard bBishops;
static Bitboard bRooks;
static Bitboard bQueens;
static Bitboard bKing;
static Bitboard wKingAndRooks;
static Bitboard bKingAndRooks;
static Bitboard wPieces;
static Bitboard bPieces;
static Bitboard pieces;

Bitboard *whitePawns = &wPawns;
Bitboard *whiteKnights = &wKnights;
Bitboard *whiteBishops = &wBishops;
Bitboard *whiteRooks = &wRooks;
Bitboard *whiteQueens = &wQueens;
Bitboard *whiteKing = &wKing;
Bitboard *blackPawns = &bPawns;
Bitboard *blackKnights = &bKnights;
Bitboard *blackBishops = &bBishops;
Bitboard *blackRooks = &bRooks;
Bitboard *blackQueens = &bQueens;
Bitboard *blackKing = &bKing;
Bitboard *whiteKingAndRooks = &wKingAndRooks;
Bitboard *blackKingAndRooks = &bKingAndRooks;
Bitboard *whitePieces = &wPieces;
Bitboard *blackPieces = &bPieces;
Bitboard *allPieces = &pieces;


void printBitboard(Bitboard* bb)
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

void initBitboards()
{
    *whitePawns = (255ULL << 48);
    *blackPawns = (255ULL << 8);
    *whiteKnights = (1ULL << 57) | (1ULL << 62);
    *blackKnights = (1ULL << 1) | (1ULL << 6);
    *whiteBishops = (1ULL << 58) | (1ULL << 61);
    *blackBishops = (1ULL << 2) | (1ULL << 5);
    *whiteRooks = (1ULL << 56) | (1ULL << 63);
    *blackRooks = (1ULL << 0) | (1ULL << 7);
    *whiteQueens = (1ULL << 59);
    *blackQueens = (1ULL << 3);
    *whiteKing = (1ULL << 60);
    *blackKing = (1ULL << 4);
    *whiteKingAndRooks = *whiteKing | *whiteRooks;
    *blackKingAndRooks = *blackKing | *blackRooks;
    *whitePieces = *whitePawns | *whiteKnights | *whiteBishops | *whiteRooks | *whiteQueens | *whiteKing;
    *blackPieces = *blackPawns | *blackKnights | *blackBishops | *blackRooks | *blackQueens | *blackKing;
    *allPieces = *whitePieces | *blackPieces;
}

static Bitboard pieces_for_color(int color)
{
    if (color == WHITE)
    {
        return *whitePawns | *whiteKnights | *whiteBishops |
               *whiteRooks | *whiteQueens | *whiteKing;
    }

    return *blackPawns | *blackKnights | *blackBishops |
           *blackRooks | *blackQueens | *blackKing;
}

static void add_move(Move *moves, size_t capacity, size_t *count,
                     int from, int to, int promotion)
{
    if (moves != NULL && *count < capacity)
    {
        moves[*count] = (Move){(uint8_t)from, (uint8_t)to, (uint8_t)promotion};
        (*count)++;
    }
}

static void add_pawn_move(Move *moves, size_t capacity, size_t *count,
                          int from, int to, int color)
{
    int promotion_rank = color == WHITE ? 0 : 7;
    if (to / 8 == promotion_rank)
    {
        add_move(moves, capacity, count, from, to, PROMOTION_QUEEN);
        add_move(moves, capacity, count, from, to, PROMOTION_ROOK);
        add_move(moves, capacity, count, from, to, PROMOTION_BISHOP);
        add_move(moves, capacity, count, from, to, PROMOTION_KNIGHT);
    }
    else
    {
        add_move(moves, capacity, count, from, to, PROMOTION_NONE);
    }
}

static void generate_sliding_moves(int from, Bitboard own_pieces,
                                   Bitboard enemy_pieces, const int *file_steps,
                                   const int *rank_steps, int direction_count,
                                   Move *moves, size_t capacity, size_t *count)
{
    int start_file = from % 8;
    int start_rank = from / 8;

    for (int direction = 0; direction < direction_count; direction++)
    {
        int file = start_file + file_steps[direction];
        int rank = start_rank + rank_steps[direction];
        while (file >= 0 && file < 8 && rank >= 0 && rank < 8)
        {
            int to = rank * 8 + file;
            Bitboard target = 1ULL << to;
            if (own_pieces & target)
            {
                break;
            }

            add_move(moves, capacity, count, from, to, PROMOTION_NONE);
            if (enemy_pieces & target)
            {
                break;
            }

            file += file_steps[direction];
            rank += rank_steps[direction];
        }
    }
}

size_t generatePseudoLegalMoves(int color, Move *moves, size_t capacity)
{
    if ((color != WHITE && color != BLACK) || moves == NULL)
    {
        return 0;
    }

    Bitboard own_pieces = pieces_for_color(color);
    Bitboard enemy_pieces = pieces_for_color(color == WHITE ? BLACK : WHITE);
    Bitboard occupied = own_pieces | enemy_pieces;
    size_t count = 0;
    int pawn_step = color == WHITE ? -1 : 1;
    int pawn_start_rank = color == WHITE ? 6 : 1;
    const int knight_file_steps[8] = {1, 2, 2, 1, -1, -2, -2, -1};
    const int knight_rank_steps[8] = {-2, -1, 1, 2, 2, 1, -1, -2};
    const int diagonal_file_steps[4] = {1, 1, -1, -1};
    const int diagonal_rank_steps[4] = {-1, 1, 1, -1};
    const int straight_file_steps[4] = {0, 0, 1, -1};
    const int straight_rank_steps[4] = {-1, 1, 0, 0};
    const int king_file_steps[8] = {1, 1, -1, -1, 0, 0, 1, -1};
    const int king_rank_steps[8] = {-1, 1, 1, -1, -1, 1, 0, 0};

    for (int from = 0; from < 64; from++)
    {
        Bitboard source = 1ULL << from;
        int file = from % 8;
        int rank = from / 8;
        if (!(own_pieces & source))
        {
            continue;
        }

        if ((*((color == WHITE) ? whitePawns : blackPawns) & source) != 0)
        {
            int next_rank = rank + pawn_step;
            if (next_rank >= 0 && next_rank < 8)
            {
                int forward = next_rank * 8 + file;
                if (!(occupied & (1ULL << forward)))
                {
                    add_pawn_move(moves, capacity, &count, from, forward, color);
                    int double_rank = rank + 2 * pawn_step;
                    if (rank == pawn_start_rank &&
                        !(occupied & (1ULL << (double_rank * 8 + file))))
                    {
                        add_move(moves, capacity, &count, from,
                                 double_rank * 8 + file, PROMOTION_NONE);
                    }
                }

                for (int file_step = -1; file_step <= 1; file_step += 2)
                {
                    int target_file = file + file_step;
                    if (target_file < 0 || target_file >= 8)
                    {
                        continue;
                    }

                    int target = next_rank * 8 + target_file;
                    if (enemy_pieces & (1ULL << target))
                    {
                        add_pawn_move(moves, capacity, &count, from, target, color);
                    }
                }
            }
            continue;
        }

        if ((*((color == WHITE) ? whiteKnights : blackKnights) & source) != 0)
        {
            for (int move = 0; move < 8; move++)
            {
                int target_file = file + knight_file_steps[move];
                int target_rank = rank + knight_rank_steps[move];
                if (target_file >= 0 && target_file < 8 &&
                    target_rank >= 0 && target_rank < 8)
                {
                    int target = target_rank * 8 + target_file;
                    if (!(own_pieces & (1ULL << target)))
                    {
                        add_move(moves, capacity, &count, from, target,
                                 PROMOTION_NONE);
                    }
                }
            }
            continue;
        }

        if ((*((color == WHITE) ? whiteBishops : blackBishops) & source) != 0)
        {
            generate_sliding_moves(from, own_pieces, enemy_pieces,
                                   diagonal_file_steps, diagonal_rank_steps, 4,
                                   moves, capacity, &count);
        }
        if ((*((color == WHITE) ? whiteRooks : blackRooks) & source) != 0)
        {
            generate_sliding_moves(from, own_pieces, enemy_pieces,
                                   straight_file_steps, straight_rank_steps, 4,
                                   moves, capacity, &count);
        }
        if ((*((color == WHITE) ? whiteQueens : blackQueens) & source) != 0)
        {
            generate_sliding_moves(from, own_pieces, enemy_pieces,
                                   diagonal_file_steps, diagonal_rank_steps, 4,
                                   moves, capacity, &count);
            generate_sliding_moves(from, own_pieces, enemy_pieces,
                                   straight_file_steps, straight_rank_steps, 4,
                                   moves, capacity, &count);
        }
        if ((*((color == WHITE) ? whiteKing : blackKing) & source) != 0)
        {
            for (int move = 0; move < 8; move++)
            {
                int target_file = file + king_file_steps[move];
                int target_rank = rank + king_rank_steps[move];
                if (target_file >= 0 && target_file < 8 &&
                    target_rank >= 0 && target_rank < 8)
                {
                    int target = target_rank * 8 + target_file;
                    if (!(own_pieces & (1ULL << target)))
                    {
                        add_move(moves, capacity, &count, from, target,
                                 PROMOTION_NONE);
                    }
                }
            }
        }
    }

    return count;
}