#pragma once
#include "Board.hpp"

enum MoveFlag {
    QUIET = 0,
    DOUBLE_PAWN_PUSH,
    KING_CASTLE,
    QUEEN_CASTLE,
    CAPTURE,
    EPASSANT,
    PROMOTION
};

struct Move {
    int from; int to;
    Piece piece;
    Piece promotedPiece = NO_PIECE;
    MoveFlag flag = QUIET;
};

