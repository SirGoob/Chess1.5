#include <iostream>
#include <vector>
#include <cmath>
#include "pieces.h"
#include "boardOperations.h"
#define DEBUG


char algebraicNotation[8] = { 'a','b','c','d','e','f','g','h' };

// Keeps track of how many times the function has been runl
static int algNotCount{ 0 };

void buildRow(int width, int height, std::vector<piece> boardState) {
	boardState;
	
	//adjusted width when translating into text
	const int textWidth{ 6 + ((width - 1) * 5) };

	// Well how would that work...
	if (height <= 0 || width <= 0)
	{
		std::cout << "Hmmmm... Hmmmm...\n";
		return;
	}


	/*// If the height is over 10, it isn't properly aligned. This gets the
	// amount of spaces needed to properly align them IN THEORY. In practice
	// it would still be unaligned since... yknow. Bigger numbers wider. I can
	// find a way to fix it later, but for now I can request 8x8
	if (algNotCount == 0) {
		static int numSpaces{ 0 };
		int i = height;
		while (i > 0) {
			i /= 10;
			numSpaces++;
		}
		std::cout << numSpaces << "\n";
	}*/

	// Prints final dividing row and algebraic notation 
	if (algNotCount == height)
	{

		std::cout << "  ";
		for (int i = 0; i < textWidth; i++)
		{
			std::cout << "-";
		}
		std::cout << "\n";
		std::cout << " ";

		for (int i{ 0 }; i < width; i++)
		{
			std::cout << "    " << algebraicNotation[i];
		}
		std::cout << "\n";
		return;
	}

	// Prints dividing rows
	std::cout << "  ";
	for (int i = 0; i < textWidth; i++)
	{
		std::cout << "-";
	}
	std::cout << "\n";

	// Prints row number and pipes separating "squares"

	std::cout << height - algNotCount << " ";
	for (int i{ 0 }; i < textWidth; i++)
	{
		if ((i % 5) == 0) {
			std::cout << "|";
		}
		else {
			std::cout << " ";
		}
	}
	std::cout << "\n";
		
	algNotCount++;
}

std::vector<piece> generateStandard() 
{
	const int width{ 8 };
	const int height{ 8 };
	width;
	height;

	std::vector<piece> board(static_cast<size_t>(width * height));

#ifdef DEBUG
	std::cout << board.size() << "\n";
	std::cout << board.capacity() << "\n";
#endif

	for (int i{ 0 }; i < width * 2; i++)
	{
		if (i >= 8) { 
			board.at(static_cast<size_t>(i)) = piece::blackPawn();
		} else if (i == 0 || i == 7) {
			board.at(static_cast<size_t>(i))= piece::blackRook();
		} else if (i == 1 || i == 6) {
			board.at(static_cast<size_t>(i)) = piece::blackKnight();
		} else if (i == 2 || i == 5) {
			board.at(static_cast<size_t>(i)) = piece::blackBishop();
		} else if (i == 3) {
			board.at(static_cast<size_t>(i)) = piece::blackQueen();
		} else if (i == 4) {
			board.at(static_cast<size_t>(i)) = piece::blackKing();
		}
	}

	for (int i{ static_cast<int>(board.capacity()) - (width * 2) }; i <= board.capacity(); i++)
	{
		if (i <= 55) {
			board.at(static_cast<size_t>(i)) = piece::whitePawn();
		} else if (i == 56 || i == 63) {
			board.at(static_cast<size_t>(i)) = piece::whiteRook();
		} else if (i == 57 || i == 62) {
			board.at(static_cast<size_t>(i)) = piece::whiteKnight();
		} else if (i == 58 || i == 61) {
			board.at(static_cast<size_t>(i)) = piece::whiteBishop();
		} else if (i == 59) {
			board.at(static_cast<size_t>(i)) = piece::whiteQueen();
		} else if (i == 60) {
			board.at(static_cast<size_t>(i)) = piece::whiteKing();
		}
	}
#ifdef DEBUG
	for (int i{ 0 }; i < board.capacity(); i++)
	{
		std::cout << board[static_cast<size_t>(i)].name << ' ';
		if (!((i + 1) % 8))
			std::cout << '\n';
	}
#endif

	return board;
}

void makeBoard(int width, int height,std::vector<piece> boardState)
{	
	for (int i{ 0 }; i <= height; i++) {
		buildRow(width, height, boardState);
	}
	if (algNotCount == height)
		algNotCount = 0;
}

