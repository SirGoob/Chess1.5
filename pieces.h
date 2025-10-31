#pragma once
#include <cstddef>
#include <vector>

/* Piece names are the following:
* K - King (Will be displayed as B/W KNG to differentiate from knight)
* Q - Queen
* R - Rook
* H - Knight (Horse to differentiate between K as king and K as knight. Still printed as K)
* B - Bishop
* P - Pawn
* 
* Team is either (B)lack or (W)hite
* Only pawns are promotable 
* Every piece starts with moved as false
* 
* Even though some things are given like a piece being unmoved upon creation
* or only pawns being promotable, if I ever get ambitious and make dumb modes
* I want these things to be changeable
*/

class boards;

class piece {
public:
    char name;
    char team;
    bool moved;
    bool promotable = false;
    piece() : name(' '), team(' '), moved(false), promotable(false) {};

    piece(char pieceName, char pieceTeam, bool pieceMoved, bool promotable)
    {
        name = pieceName;
        team = pieceTeam;
        moved = pieceMoved;
        if (name == 'P')
            promotable = true;
    }
    
    static piece blackPawn()   { return piece('P', 'B', false, false); }
    static piece blackQueen()  { return piece('Q', 'B', false, false); }
    static piece blackKing()   { return piece('K', 'B', false, false); }
    static piece blackKnight() { return piece('H', 'B', false, false); }
    static piece blackRook()   { return piece('R', 'B', false, false); }
    static piece blackBishop() { return piece('B', 'B', false, false); }

    static piece whitePawn()   { return piece('P', 'W', false, false); }
    static piece whiteQueen()  { return piece('Q', 'W', false, false); }
    static piece whiteKing()   { return piece('K', 'W', false, false); }
    static piece whiteKnight() { return piece('H', 'W', false, false); }
    static piece whiteRook()   { return piece('R', 'W', false, false); }
    static piece whiteBishop() { return piece('B', 'W', false, false); }

    static std::vector<size_t> rookMoveList(size_t piecePos, const boards &board);
    static std::vector<size_t> knightMoveList(size_t piecePos, const boards &board);
    static std::vector<size_t> bishopMoveList(size_t piecePos, const boards &board);
    static std::vector<size_t> pawnMoveList(size_t piecePos, const boards &board);
    static std::vector<size_t> queenMoveList(size_t piecePos, const boards &board);
    static std::vector<size_t> kingMoveList(size_t piecePos, const boards &board);

    static std::vector<size_t> getPieceMoves(char pieceName, size_t piecePos, const boards &board);
};