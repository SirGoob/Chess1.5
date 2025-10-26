#pragma once
#include "pieces.h"

class boards
{
private:
	size_t boardWidth{ 0 };
	size_t boardHeight{ 0 };
public:
	std::vector<piece> mainBoard;
	std::vector<piece> capturedPieces;
	char algNotationLetter[8] = { 'a','b','c','d','e','f','g','h' };

	void setHeight(size_t h) { boards::boardHeight = h; }
	void setWidth(size_t w) { boards::boardWidth = w; }
	

	size_t getHeight() { return boards::boardHeight; }
	size_t getWidth() { return boards::boardWidth; }
	size_t getSize() { return mainBoard.size(); }

	static void makeBoard(boards board);

};

boards standardBoard();
size_t algNotToI(std::string_view pos, boards board);
