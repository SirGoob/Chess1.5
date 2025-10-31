#pragma once
#include "pieces.h"

class boards
{
private:
	size_t boardWidth{ 0 };
	size_t boardHeight{ 0 };
public:
	std::vector<piece> mainBoard;
	std::vector<char> whiteTeamsCapturedPieces;
	std::vector<char> blackTeamsCapturedPieces;
	char algNotationLetter[8] = { 'a','b','c','d','e','f','g','h' };

	void setHeight(size_t h) { boards::boardHeight = h; }
	void setWidth(size_t w) { boards::boardWidth = w; }
	

	size_t getHeight() const { return boards::boardHeight; }
	size_t getWidth() const { return boards::boardWidth; }
	size_t getSize() const { return mainBoard.size(); }

	void promotePawn(size_t position, char newPieceType);
	char checkForWinner();
};

void move(boards& board, size_t piecePos, size_t destination, char playingTeam);
boards standardBoard();