#pragma once
#include <iostream>
#include <array>
#include <cstdint>
#include <string>

enum Piece {
    WHITE_PAWN,
    WHITE_KNIGHT,
    WHITE_BISHOP,
    WHITE_ROOK,
    WHITE_QUEEN,
    WHITE_KING,
    BLACK_PAWN,
    BLACK_KNIGHT,
    BLACK_BISHOP,
    BLACK_ROOK,
    BLACK_QUEEN,
    BLACK_KING,
    NO_PIECE
};

enum Color {
    WHITE,
    BLACK,
    BOTH
};

enum Castling {
    WK = 1, 
    WQ = 2,
    BK = 4, 
    BQ = 8  
};

inline int getLSB(uint64_t bb) {
    return __builtin_ctzll(bb);
}

inline int popLSB(uint64_t& bb) {
    int sq = __builtin_ctzll(bb);
    bb &= bb - 1;
    return sq;
}

struct Board{
    std::array<uint64_t,12> bitboards{};
    std::array<uint64_t,3> occupied{};
    Color sideToMove = WHITE;
    int enPassantSquare = -1;
    int castlingRights = 0;
    void updateOccupied();
    Piece getPieceAt(int square) const;
    void getBoard() const;
    void loadFEN(const std::string& fen);
    bool isAttacked(int square, Color attackerColor) const;
};