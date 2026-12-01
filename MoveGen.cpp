#include<iostream>
#include <vector>
#include <cstdint>
#include "Board.hpp"
#include "MoveGen.hpp"
#include "Figures.hpp"


static void addPieceMoves(Piece piece, int from, uint64_t attacks, uint64_t enemyPieces, std::vector<Move>& moves) {
    while (attacks) {
        int to = popLSB(attacks);
        MoveFlag flag = (enemyPieces & (1ULL << to)) ? CAPTURE : QUIET;
        moves.push_back({from, to, piece, NO_PIECE, flag});
    }
}

void generateMoves(const Board& board, std::vector<Move>& moves){
    moves.clear();

    Color us = board.sideToMove;
    uint64_t friendlyPieces = (us == WHITE ? board.occupied[WHITE] : board.occupied[BLACK]);
    uint64_t enemyPieces = (us == WHITE ? board.occupied[BLACK] : board.occupied[WHITE]);
    uint64_t allPieces = board.occupied[BOTH];

    Piece knight = (us == WHITE) ? WHITE_KNIGHT : BLACK_KNIGHT;
    Piece king   = (us == WHITE) ? WHITE_KING   : BLACK_KING;
    Piece rook   = (us == WHITE) ? WHITE_ROOK   : BLACK_ROOK;
    Piece bishop = (us == WHITE) ? WHITE_BISHOP : BLACK_BISHOP;
    Piece queen  = (us == WHITE) ? WHITE_QUEEN  : BLACK_QUEEN;

    uint64_t knightsBB = board.bitboards[knight];
    while (knightsBB) {
        int from = popLSB(knightsBB);
        uint64_t attacks = knightsAttacks[from] & ~friendlyPieces;
        addPieceMoves(knight, from, attacks, enemyPieces, moves);
    }

    uint64_t kingBB = board.bitboards[king];
    while (kingBB) {
        int from = popLSB(kingBB);
        uint64_t attacks = kingAttacks[from] & ~friendlyPieces;
        addPieceMoves(king, from, attacks, enemyPieces, moves);
    }

    uint64_t rooksBB = board.bitboards[rook];
    while (rooksBB) {
        int from = popLSB(rooksBB);
        uint64_t attacks = initRookAttack(from, allPieces) & ~friendlyPieces;
        addPieceMoves(rook, from, attacks, enemyPieces, moves);
    }

    uint64_t bishopsBB = board.bitboards[bishop];
    while (bishopsBB) {
        int from = popLSB(bishopsBB);
        uint64_t attacks = initBishopAttack(from, allPieces) & ~friendlyPieces;
        addPieceMoves(bishop, from, attacks, enemyPieces, moves);
    }

    uint64_t queensBB = board.bitboards[queen];
    while (queensBB) {
        int from = popLSB(queensBB);
        uint64_t attacks = initQueenAttack(from, allPieces) & ~friendlyPieces;
        addPieceMoves(queen, from, attacks, enemyPieces, moves);
    }

    Piece pawn = (us == WHITE ? WHITE_PAWN : BLACK_PAWN);
    uint64_t pawnBB = board.bitboards[pawn];

    while (pawnBB) {
        int from = popLSB(pawnBB);
        int rank = from >> 3;

        int to = (us == WHITE ? from + 8 : from - 8);
        bool isSpace = !(allPieces & (1ULL << to));
        bool isPromoRank = (us == WHITE ? (rank == 6) : (rank == 1));
        if (isSpace) {
            if (isPromoRank) {
                moves.push_back({from, to, pawn, (us == WHITE ? WHITE_QUEEN  : BLACK_QUEEN),  PROMOTION});
                moves.push_back({from, to, pawn, (us == WHITE ? WHITE_ROOK   : BLACK_ROOK),   PROMOTION});
                moves.push_back({from, to, pawn, (us == WHITE ? WHITE_BISHOP : BLACK_BISHOP), PROMOTION});
                moves.push_back({from, to, pawn, (us == WHITE ? WHITE_KNIGHT : BLACK_KNIGHT), PROMOTION});
            } else {
                moves.push_back({from, to, pawn, NO_PIECE, QUIET});

                bool isStartRank = (us == WHITE ? (rank == 1) : (rank == 6));
                int to2 = (us == WHITE ? from + 16 : from - 16);
                bool isDoubleSpace = !(allPieces & (1ULL << to2));
                if (isStartRank && isDoubleSpace) {
                    moves.push_back({from, to2, pawn, NO_PIECE, DOUBLE_PAWN_PUSH});
                }
            }
        }
        uint64_t attacks = pawnAttacks[us][from] & enemyPieces;
        while(attacks){
            int to = popLSB(pawnBB);
            if(isPromoRank){
                moves.push_back({from, to, pawn, (us == WHITE ? WHITE_QUEEN  : BLACK_QUEEN),  PROMOTION});
                moves.push_back({from, to, pawn, (us == WHITE ? WHITE_ROOK   : BLACK_ROOK),   PROMOTION});
                moves.push_back({from, to, pawn, (us == WHITE ? WHITE_BISHOP : BLACK_BISHOP), PROMOTION});
                moves.push_back({from, to, pawn, (us == WHITE ? WHITE_KNIGHT : BLACK_KNIGHT), PROMOTION});
            } else moves.push_back({from,to,pawn,NO_PIECE,CAPTURE});

        }
        if (board.enPassantSquare != -1) {
            if (pawnAttacks[us][from] & (1ULL << board.enPassantSquare)) {
                moves.push_back({from, board.enPassantSquare, pawn, NO_PIECE, ENPASSANT});
            }
        }
    }


    if(us == WHITE){
        if (board.castlingRights & WK) {
            if (!(allPieces & ((1ULL << 5) | (1ULL << 6)))) {
                if (!board.isAttacked(4, BLACK) && !board.isAttacked(5, BLACK) && !board.isAttacked(6, BLACK)) {
                    moves.push_back({4, 6, WHITE_KING, NO_PIECE, KING_CASTLE});
                }
            }
        }
        if (board.castlingRights & WQ) {
            if (!(allPieces & ((1ULL << 1) | (1ULL << 2) | (1ULL << 3)))) {
                if (!board.isAttacked(4, BLACK) && !board.isAttacked(3, BLACK) && !board.isAttacked(2, BLACK)) {
                    moves.push_back({4, 2, WHITE_KING, NO_PIECE, QUEEN_CASTLE});
                }
            }
        } else {
            if (board.castlingRights & BK) {
                if (!(allPieces & ((1ULL << 61) | (1ULL << 62)))) {
                    if (!board.isAttacked(60, WHITE) && !board.isAttacked(61, WHITE) && !board.isAttacked(62, WHITE)) {
                        moves.push_back({60, 62, BLACK_KING, NO_PIECE, KING_CASTLE});
                    }
                }
            }
            if (board.castlingRights & BQ) {
                if (!(allPieces & ((1ULL << 57) | (1ULL << 58) | (1ULL << 59)))) {
                    if (!board.isAttacked(60, WHITE) && !board.isAttacked(59, WHITE) && !board.isAttacked(58, WHITE)) {
                        moves.push_back({60, 58, BLACK_KING, NO_PIECE, QUEEN_CASTLE});
                    }
                }
            }
        }
    }
}