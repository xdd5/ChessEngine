#include <iostream>
#include <cstdint>
#include <array>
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
const char* pieceChars = "PNBRQKpnbrqk.";

struct Board{
    std::array<uint64_t,12> bitboards{};
    std::array<uint64_t,3> occupied{};

    Color sideToMove = WHITE;
    int enPassantSquare = -1;
    int castlingRights = 0;
    
    void updateOccupied(){
        occupied[WHITE] = 0ULL; occupied[BLACK] = 0ULL; occupied[BOTH] = 0ULL;
        for(int i = 0; i<12;i++){
            if(i < 6) occupied[WHITE] |= bitboards[i];
            else occupied[BLACK] |= bitboards[i];
        }
        occupied[BOTH] = occupied[WHITE] | occupied[BLACK];
    }

    Piece getPieceAt(int square)const {
        if(!(occupied[BOTH] & (1ULL << square))) return NO_PIECE;
        for(int i = 0 ; i<12 ; i++){
            if(bitboards[i] & (1ULL << square)) return static_cast<Piece>(i);
        }
        return NO_PIECE;
    }

    void getBoard() const{
        for(int y = 7 ; y >= 0; y-- ){
            for(int x = 0 ; x < 8; x++){
                int square = y*8 + x;
                Piece p = getPieceAt(square);
                std::cout<< pieceChars[p] << " ";
            }
            std::cout << '\n';
        }
        std::cout << (sideToMove == WHITE ? "WHITE" : "BLACK") << " to move";

    }
    void loadFEN(const std::string& fen) {
        for(int i = 0 ; i<12; i++){
            bitboards[i] = 0ULL;
        }
        castlingRights = 0;
        enPassantSquare = -1;
        int a = 0;
        int y = 7;
        int x = 0;
        for(int idx = 0 ; idx <fen.length(); idx++){
            if(fen[idx] == ' ') break;
            else if (fen[idx] == '/') {y-=1; x = 0;}
            else if (fen[idx] >= '1' && fen[idx] <= '8') {x += fen[idx] - '0';}
            else {
                Piece piece = NO_PIECE;
                switch(fen[idx]){
                    case 'P': piece = WHITE_PAWN;   break;
                    case 'N': piece = WHITE_KNIGHT; break;
                    case 'B': piece = WHITE_BISHOP; break;
                    case 'R': piece = WHITE_ROOK;   break;
                    case 'Q': piece = WHITE_QUEEN;  break;
                    case 'K': piece = WHITE_KING;   break;
                    case 'p': piece = BLACK_PAWN;   break;
                    case 'n': piece = BLACK_KNIGHT; break;
                    case 'b': piece = BLACK_BISHOP; break;
                    case 'r': piece = BLACK_ROOK;   break;
                    case 'q': piece = BLACK_QUEEN;  break;
                    case 'k': piece = BLACK_KING;   break;
                }
                int square = y * 8 + x;
                if(piece !=NO_PIECE) bitboards[piece] |= (1ULL << square);
                x+=1;
            }
            a+=1;
        }  
        if(a+1 < fen.length()){
            sideToMove = fen[a + 1] == 'w' ? WHITE : BLACK;
        }
        a+=3;
        while (a < fen.length() && fen[a] != ' '){
            switch (fen[a]) {
                case 'K': castlingRights |= (1 << 0); break;
                case 'Q': castlingRights |= (1 << 1); break;
                case 'k': castlingRights |= (1 << 2); break;
                case 'q': castlingRights |= (1 << 3); break;
            }
            a++;
        }
        a++;
        if (a+1 < fen.length() && fen[a] != '-'){
            int x = fen[a] - 'a';
            int y = fen[a+1] - '0';
            enPassantSquare = y * 8 + x;
        }
        updateOccupied();
     }
    bool isAttacked(int square, Color attackerColor) const {
        if(attackerColor = WHITE){
            if(pawnAttacks[BLACK][square] & bitboards[WHITE_PAWN]) return true;
        } else {
            if(pawnAttacks[WHITE][square] & bitboards[BLACK_PAWN]) return true;
        }

        Piece knight = (attackerColor == WHITE) ? WHITE_KNIGHT : BLACK_KNIGHT;
        Piece king   = (attackerColor == WHITE) ? WHITE_KING   : BLACK_KING;
        Piece rook   = (attackerColor == WHITE) ? WHITE_ROOK   : BLACK_ROOK;
        Piece bishop = (attackerColor == WHITE) ? WHITE_BISHOP : BLACK_BISHOP;
        Piece queen  = (attackerColor == WHITE) ? WHITE_QUEEN  : BLACK_QUEEN;

        if (knightsAttacks[square] & bitboards[knight]) return true;
        if (kingAttacks[square]    & bitboards[king])   return true;

        if (initingRookAttack(square, occupied[BOTH])   & (bitboards[rook] | bitboards[queen]))   return true;
        if (initingBishopAttack(square, occupied[BOTH]) & (bitboards[bishop] | bitboards[queen])) return true;

        return false;

    }
};


