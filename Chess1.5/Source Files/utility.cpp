#include <iostream>
#include <string_view>
#include <cctype>
#include "boardOperations.h"

void deleteXLines(size_t x)
{
	for (size_t i{ 0 }; i < x; i++)
		std::cout << "\033[1A";
	std::cout << "\033[K";
}

size_t algNotToI(std::string_view pos, const boards& board)
{
    char colLetter;
    int rowNum;

    if (pos.length() != 2)
    {
<<<<<<< HEAD
=======
        //std::cout << "Improper notation.\n";
>>>>>>> master
        return static_cast<size_t>(-1);
    }

    // Allows the player to input the position with digit or letter first
    if (isalpha(pos.front()) && isdigit(pos.back()))
    {
        colLetter = static_cast<char>(tolower(pos.front()));
        rowNum = pos.back() - '0';
    } else if (isalpha(pos.back()) && isdigit(pos.front())) {
        colLetter = static_cast<char>(tolower(pos.back()));
        rowNum = pos.front() - '0';
    } else {
        return static_cast<size_t>(-1);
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
    return static_cast<size_t>(-1);
}

// Returns true if the given and chosen piece aren't the same, false otherwise
bool sameTeamCheck(size_t chosenPiecePos, size_t indexPiecePos, const std::vector<piece>& boardState)
{
	return boardState[chosenPiecePos].team != boardState[indexPiecePos].team;
}

// Adds indices to available moves if a space is empty before returning false. 
// If it isn't empty, it checks if the piece is on a different team. If so, add
// the index to the available moves (capturing a piece) before returning true. 
// If it is the same team, it returns true. This function is only used in if 
// statements to  if a movement direction should break which is why it returns 
// true or false.
bool modifyMoves(size_t i, char iPieceTeam, char chosenPieceTeam, std::vector<size_t>& moves)
{
	if (iPieceTeam != ' ') {
		if (iPieceTeam == chosenPieceTeam) {
			return true;
		}
		else {
			moves.push_back(i);
			return true;
		}
	}
	else {
		moves.push_back(i);
	}
	return false;
}

/*
* algNotation___ -> Algebraic notation for the chest board
* tracker -> keeps track of index when putting pieces onto board
* textWidth -> 	how many characters wide the board is
*/
void printBoard(const boards& board)
{

	std::cout << "\033[1;1H";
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
				std::cout << "    " << board.algNotationLetter[j];
			}
			std::cout << "\n\n";
			return;
		}

		// Creates dividing rows when even, squares with pieces when odd
		if (((i % 2) == 0))
		{
			std::cout << "  ";
			for (size_t j{ 0 }; j < textWidth; j++)
				std::cout << "-";
			std::cout << "\n";
		} else {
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

