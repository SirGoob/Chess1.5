#pragma once
#include <cmath>
#include <vector>
#include <string>
#include <iostream>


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

// Given a position in algebraic notation, converts it to an index for vector access
//int algNotToI(std::string_view pos, int width);

class piece {
public:
    char name;
    char team;
    bool moved;
    bool promotable = false;
    piece() : name(' '), team(' '), moved(false), promotable(false) {};

    piece(char pieceName, char pieceTeam, bool pieceMoved)
    {
        name = pieceName;
        team = pieceTeam;
        moved = pieceMoved;
        if (name == 'P')
            promotable = true;
    }
    
    static piece blackPawn()   { return piece('P', 'B', false); }
    static piece blackQueen()  { return piece('Q', 'B', false); }
    static piece blackKing()   { return piece('K', 'B', false); }
    static piece blackKnight() { return piece('H', 'B', false); }
    static piece blackRook()   { return piece('R', 'B', false); }
    static piece blackBishop() { return piece('B', 'B', false); }

    static piece whitePawn()   { return piece('P', 'W', false); }
    static piece whiteQueen()  { return piece('Q', 'W', false); }
    static piece whiteKing()   { return piece('K', 'W', false); }
    static piece whiteKnight() { return piece('H', 'W', false); }
    static piece whiteRook()   { return piece('R', 'W', false); }
    static piece whiteBishop() { return piece('B', 'W', false); }

    // Add horizontal as a static member function declaration
    static std::vector<size_t> rookMoveList(int width, size_t piecePos, const std::vector<piece>& boardState);
    static std::vector<size_t> knightMoveList(int width, size_t piecePos, const std::vector<piece>& boardState);
    static std::vector<size_t> bishopMoveList(int width, size_t piecePos, const std::vector<piece>& boardState);
    static std::vector<size_t> pawnMoveList(int width, size_t piecePos, const std::vector<piece>& boardState);
    static std::vector<size_t> queenMoveList(int width, size_t piecePos, const std::vector<piece>& boardState);
    static std::vector<size_t> kingMoveList(int width, size_t piecePos, const std::vector<piece>& boardState);



};