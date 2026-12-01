#include <iostream>
#include <cstdint>
#include <string>
#include <array>
#include "Board.cpp"

std::array<std::array<uint64_t, 64>, 2> pawnAttacks{};
std::array<uint64_t,64> knightsAttacks{};
std::array<uint64_t,64> kingAttacks{};


uint64_t initPawnAttack(Color color, int square){
    uint64_t attacks = 0ULL;

    int x = square % 8;
    int y = square / 8;
    if(color == WHITE){
        int newY = y+1;
        if (newY >= 0 && newY < 8){
            if(x - 1 >=0)  {int target = newY*8 +x-1; attacks |= (1ULL << target);}
            if(x + 1 <8)  {int target = newY*8 +x+1; attacks |= (1ULL << target);}
        }
    }
    else if(color == BLACK){
        int newY = y-1;
        if (newY >= 0 && newY < 8){
            if(x - 1 >=0)  {int target = newY*8 +x-1; attacks |= (1ULL << target);}
            if(x + 1 <8)  {int target = newY*8 +x+1; attacks |= (1ULL << target);}
        }
    }
    return attacks;
}


uint64_t initKnightAttack(int square){
    uint64_t attacks = 0ULL;

    int x = square % 8;
    int y = square / 8;
    const int dx[8] = {-2, -1, 1, 2,  2,  1, -1, -2};
    const int dy[8] = { 1,  2, 2, 1, -1, -2, -2, -1}; 
    for(int i = 0; i<8; i++){
        int newY = y + dy[i];
        int newX = x + dx[i];
        if (newX >= 0 && newX < 8 && newY >= 0 && newY < 8){
            int target = newY * 8 + newX;
            attacks |= (1ULL << target);
        }
    }
    return attacks;
}

uint64_t initKingAttack(int square){
    uint64_t attacks = 0ULL;
    int x = square % 8;
    int y = square / 8;

    for(int dy = -1; dy <=1 ; dy++){
        for(int dx = -1; dx <=1 ; dx++){
            if (dx == 0 && dy == 0) continue;
            int newX = x + dx;
            int newY = y + dy;
            if (newX >= 0 && newX < 8 && newY >= 0 && newY < 8){
            int target = newY * 8 + newX;
            attacks |= (1ULL << target);
        }
        }
    }
    return attacks;

}


uint64_t initingRookAttacks(int square, uint64_t blockers){
    uint64_t attacks = 0ULL;
    int x = square % 8;
    int y = square / 8;

    for(int left = x - 1; left>=0 ; left--){
        int target = y*8 + left;
        attacks |= (1ULL << target);
        if (blockers & (1ULL << target)) break;
    }
    for(int right = x + 1; right<8 ; right++){
        int target = y*8 + right;
        attacks |= (1ULL << target);
        if (blockers & (1ULL << target)) break;
    }
    for(int up = y + 1; up<8 ; up++){
        int target = up*8 + x;
        attacks |= (1ULL << target);
        if (blockers & (1ULL << target)) break;
    }
    for(int down = y - 1; down>=0 ; down--){
        int target = down*8 + x;
        attacks |= (1ULL << target);
        if (blockers & (1ULL << target)) break;
    }
    return attacks;
}

uint64_t initingBishopAttacks(int square, uint64_t blockers){
    uint64_t attacks = 0ULL;
    int x = square % 8;
    int y = square /8;

    for (int x_right = x + 1, y_up = y + 1; x_right < 8 && y_up < 8; x_right++, y_up++) {
        int target = 8 * y_up + x_right;
        attacks |= (1ULL << target);
        if (blockers & (1ULL << target)) break;
    }
    for (int x_left = x - 1, y_up = y + 1; x_left >= 0 && y_up < 8; x_left--, y_up++) {
        int target = 8 * y_up + x_left;
        attacks |= (1ULL << target);
        if (blockers & (1ULL << target)) break;
    }

    for (int x_right = x + 1, y_down = y - 1; x_right < 8 && y_down >= 0; x_right++, y_down--) {
        int target = 8 * y_down + x_right;
        attacks |= (1ULL << target);
        if (blockers & (1ULL << target)) break;
    }

    for (int x_left = x - 1, y_down = y - 1; x_left >= 0 && y_down >= 0; x_left--, y_down--) {
        int target = 8 * y_down + x_left;
        attacks |= (1ULL << target);
        if (blockers & (1ULL << target)) break;
    }

    return attacks;
}

uint64_t initingQueenAttack(int square, uint64_t blockers){
    return initingBishopAttacks(square,blockers) | initingRookAttack(square,blockers);
}


void initAllAttacks() {
    for (int sq = 0; sq < 64; sq++) {
        pawnAttacks[WHITE][sq] = initPawnAttack(WHITE, sq);
        pawnAttacks[BLACK][sq] = initPawnAttack(BLACK, sq);
        knightsAttacks[sq]     = initKnightAttack(sq);
        kingAttacks[sq]        = initKingAttack(sq);
    }
}

void printBitboard(uint64_t bb) {
    for (int rank = 7; rank >= 0; rank--) {
        for (int file = 0; file < 8; file++) {
            int sq = rank * 8 + file;
            std::cout << ((bb & (1ULL << sq)) ? "1 " : ". ");
        }
        std::cout << '\n';
    }
    std::cout << '\n';
}

