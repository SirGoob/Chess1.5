#include <iostream>
#include <vector>
#include <cstdlib>
#include <algorithm>
#include <cctype>
#include "pieces.h"
#include "boardOperations.h"
#define DEBUG

size_t algNotToI(std::string_view pos, boards board)
{
	char colLetter;
	int rowNum;

	if (pos.length() != 2)
	{
		std::cout << "Improper notation.\n";
		return NULL;
	}

	// Just allows the player to input the position with digit or letter first
	if (isalpha(pos.front()) && isdigit(pos.back()))
	{
		colLetter = static_cast<char>(tolower(pos.front()));
		rowNum = pos.back() - '0';
	}
	else if (isalpha(pos.back()) && isdigit(pos.front())) {
		colLetter = static_cast<char>(tolower(pos.back()));
		rowNum = pos.front() - '0';
	}
	else {
		std::cout << "Improper notation. Please provide a valid file and rank.";
		return NULL;
	}

#ifdef DEBUG
	std::cout << "The selected position is in file " << colLetter << ", rank " << rowNum << '\n';
#endif

	for (size_t i = 0; i < sizeof(board.algNotationLetter) / sizeof(board.algNotationLetter[0]); ++i)
	{
		if (rowNum > board.getHeight() || rowNum < 1)
			break;
		if (board.algNotationLetter[i] == colLetter)
		{
#ifdef DEBUG
			std::cout << "The index position of " << pos << " is " << board.getSize() - (board.getWidth() - i) - (board.getWidth() * (rowNum - 1)) << '\n';
#endif
			return board.getSize() - (board.getWidth() - i) - (board.getWidth() * (rowNum - 1));
		}
	}
	 std::cout << "The board position inputted is out of the boards bounds \n";
	 return NULL;
}


/*
* algNotation___ -> Algebraic notation for the chest board
* tracker -> keeps track of index when putting pieces onto board
* textWidth -> 	how many characters wide the board is
*/
void boards::makeBoard (boards board)
{
	size_t height = board.getHeight();
	size_t width = board.getWidth();

	std::vector<size_t> algNotationNums;
	for (size_t i = height; i > 0; i--)
		algNotationNums.push_back(i);

	size_t tracker{ 0 };

	const size_t textWidth{ 6 + ((width - 1) * 5) };

	// Generates board
	for (size_t i{ 0 }; i < (width + height) + 1; i++)
	{
		// creates final dividing line and algebraic letter notation
		if (i == (width + height))
		{
			std::cout << "  ";
			for (size_t j{ 0 }; j < textWidth; j++)
			{
				std::cout << "-";
			}
			std::cout << "\n";

			std::cout << ' ';
			for (size_t j{ 0 }; j < width; j++)
			{
				std::cout << "    " <<  board.algNotationLetter[j];
			}
			std::cout << "\n\n";
			return;
		}

		// Creates dividing rows when even, squares with pieces when odd
		if (((i % 2) == 0))
		{
			std::cout << "  ";
			for (size_t j{ 0 }; j < textWidth; j++)
			{
				std::cout << "-";
			}
			std::cout << "\n";
		}
		else {
			std::cout << algNotationNums[i / 2] << " ";
			for (size_t j{ 0 }; j < width; j++)
			{
				// Case to print king as KNG and Knights as K for clarity
				if (board.mainBoard[tracker].name == 'K')
					std::cout << '|' << board.mainBoard[tracker].team << "KNG";
				else if (board.mainBoard[tracker].name == 'H')
					std::cout << '|' << ' ' << board.mainBoard[tracker].team << 'K' << ' ';
				else
					std::cout << '|' << ' ' << board.mainBoard[tracker].team << board.mainBoard[tracker].name << ' ';
				tracker++;
			}
			std::cout << "|\n";
		}
	}
}


boards standardBoard()
{
	boards standardBoard;

	standardBoard.setHeight(8);
	standardBoard.setWidth(8);
	standardBoard.mainBoard.resize(standardBoard.getWidth() * standardBoard.getHeight());
#ifdef DEBUG
	std::cout << "The board is of length: " << standardBoard.getSize() << ", width: " << standardBoard.getWidth() << ", and height: " << standardBoard.getHeight() << "\n\n";
#endif
	standardBoard.mainBoard.at(0) = piece::blackRook();
	standardBoard.mainBoard.at(1) = piece::blackKnight();
	standardBoard.mainBoard.at(2) = piece::blackBishop();
	standardBoard.mainBoard.at(3) = piece::blackQueen();
	standardBoard.mainBoard.at(4) = piece::blackKing();
	standardBoard.mainBoard.at(5) = piece::blackBishop();
	standardBoard.mainBoard.at(6) = piece::blackKnight();
	standardBoard.mainBoard.at(7) = piece::blackRook();
	for (size_t i{ 8 }; i < 16; i++)
		standardBoard.mainBoard.at(i) = piece::blackPawn();

	standardBoard.mainBoard.at(56) = piece::whiteRook();
	standardBoard.mainBoard.at(57) = piece::whiteKnight();
	standardBoard.mainBoard.at(58) = piece::whiteBishop();
	standardBoard.mainBoard.at(59) = piece::whiteQueen();
	standardBoard.mainBoard.at(60) = piece::whiteKing();
	standardBoard.mainBoard.at(61) = piece::whiteBishop();
	standardBoard.mainBoard.at(62) = piece::whiteKnight();
	standardBoard.mainBoard.at(63) = piece::whiteRook();
	for (size_t i{ 48 }; i < 56; i++)
		standardBoard.mainBoard.at(i) = piece::whitePawn();

	return standardBoard;
}