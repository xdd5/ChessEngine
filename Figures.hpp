#pragma once
#include <cstdint>
#include <array>
#include "Board.hpp" 

extern std::array<std::array<uint64_t, 64>, 2> pawnAttacks;
extern std::array<uint64_t, 64> knightsAttacks;
extern std::array<uint64_t, 64> kingAttacks;

uint64_t initPawnAttack(Color color, int square);
uint64_t initKnightAttack(int square);
uint64_t initKingAttack(int square);
void initAllAttacks();

uint64_t initRookAttack(int square, uint64_t blockers);
uint64_t initBishopAttack(int square, uint64_t blockers);
uint64_t initQueenAttack(int square, uint64_t blockers);