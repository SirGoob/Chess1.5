#include <iostream>
#include <vector>
#include <cstdlib>
#include "pieces.h"
#include "boardOperations.h"
//#define DEBUG


int algNotToI(std::string_view pos, int width)
{
	switch (pos.front())
	{
	case 'a':
		//std::cout << (width * (pos.back() - '1'));
		return (width * (pos.back() - '1'));
	case 'b':
		//std::cout << (width * (pos.back() - '1') + 1);
		return (width * (pos.back() - '1') + 1);
	case 'c':
		//std::cout << (width * (pos.back() - '1') +2);
		return (width * (pos.back() - '1') + 2);
	case 'd':
		//std::cout << (width * (pos.back() - '1') + 3);
		return (width * (pos.back() - '1') + 3);
	case 'e':
		//std::cout << (width * (pos.back() - '1') +4);
		return (width * (pos.back() - '1') + 4);
	case 'f':
		//std::cout << (width * (pos.back() - '1') + 5);
		return (width * (pos.back() - '1') + 5);
	case 'g':
		//std::cout << (width * (pos.back() - '1') +6);
		return (width * (pos.back() - '1') + 6);
	case 'h':
		//std::cout << (width * (pos.back() - '1') + 7);
		return (width * (pos.back() - '1') + 7);
	}
	return -1;
}

/*std::vector<size_t> move(std::vector<piece> boardState)
{
	std::string algNtnPos;
	std::cout << "What piece would you like to move (input board position):";
	std::cin >> algNtnPos;

	int vectorPos = algNotToI(algNtnPos, static_cast<int>(boardState.capacity()));
	piece selectedPiece = boardState[static_cast<size_t>(vectorPos)];

	std::cout << "Where would you like to move the piece?";

	return;


}*/

std::vector<piece> generateStandard() 
{
	const int width{ 8 };
	const int height{ 8 };
	width;
	height;

	std::vector<piece> board(static_cast<size_t>(width * height));

#ifdef DEBUG
	std::cout << "The size of this board is: " << board.capacity() << '\n';
#endif

	for (int i{ 0 }; i < width * 2; i++)
	{
		if (i >= width) { 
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

	for (int i{ static_cast<int>(board.size()) - (width * 2) }; i <= board.size(); i++)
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


	return board;
}

/* 
* algNotation___ -> Algebraic notation for the chest board
* tracker -> keeps track of index when putting pieces onto board
* textWidth -> 	how many characters wide the board is
* 
*/
void makeBoard(int width, int height,std::vector<piece> boardState)
{
	char algNotationLtr[8] = { 'a','b','c','d','e','f','g','h' };

	std::vector<int> algNotationNums;
	for (int i = height; i > 0; i--)
		algNotationNums.push_back(i);
	
	size_t tracker{ 0 };
	
	const int textWidth{ 6 + ((width - 1) * 5) };

	// Generates board
	for (int i{ 0 }; i< (width + height) + 1; i++)
	{
		// creates final dividing line and algebraic letter notation
		if (i == (width + height))
		{
			std::cout << "  ";
			for (int j{ 0 }; j < textWidth; j++)
			{
				std::cout << "-";
			}
			std::cout << "\n";

			std::cout << ' ';
			for (int j{ 0 }; j < width; j++)
			{
				std::cout << "    " << algNotationLtr[j];
			}
			std::cout << "\n";
			return;
		}

		// Creates dividing rows when even, squares with pieces when odd
		if (((i % 2) == 0))
		{
			std::cout << "  ";
			for (int j{ 0 }; j < textWidth; j++)
			{
				std::cout << "-";
			}
			std::cout << "\n";
		} else {
			std::cout << algNotationNums[static_cast<size_t>(i/2)] << " ";
			for (int j{ 0 }; j < width; j++)
			{
				// Case to print king as KNG and Knights as K for clarity
				if(boardState[tracker].name == 'K')
					std::cout << '|' << boardState[tracker].team << "KNG";
				else if (boardState[tracker].name == 'H')
					std::cout << '|' << ' ' << boardState[tracker].team << 'K' << ' ';
				else
					std::cout << '|' << ' ' << boardState[tracker].team << boardState[tracker].name << ' ';
				tracker++;
			}
			std::cout << "|\n";
		}
	}
}