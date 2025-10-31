#include <iostream>
#include <string>
#include <vector>
#include "boardOperations.h"
#include "utility.h"


size_t getValidPieceIndex(const boards& board, char playingTeam)
{
	std::string algNotnPos;
	size_t indexPos;
	piece selectedPiece;

	std::cout << "Enter the position of you piece you'd like to move: ";
	std::cout << "\033[K";

	while (true)
	{
		std::cin >> algNotnPos;
		indexPos = algNotToI(algNotnPos, board);

		if (indexPos == static_cast<size_t>(-1))
		{
			deleteXLines(1);
			std::cout << "The position entered is out of bounds. Please select another position: ";
			continue;
		}

		selectedPiece = board.mainBoard[indexPos];

		// Makes sure selected piece isn't an empty square
		if (selectedPiece.team == ' ')
		{
			deleteXLines(1);
			std::cout << "There is no piece there. Please select another position: ";
			continue;
		}

		// Makes sure selected piece isn't on the opposite team
		if (selectedPiece.team != playingTeam)
		{
			deleteXLines(1);
			std::cout << "The piece you selected isn't yours. Please select another position: ";
			continue;
		}

		// Makes sure selected piece can move
		if (selectedPiece.getPieceMoves(selectedPiece.name, indexPos, board).empty())
		{
			deleteXLines(1);
			std::cout << "The piece you selected has no moves from its current position. Please select another position: ";
			continue;
		}
		break;
	}

	return indexPos;
}

size_t getValidMove(const boards& board, std::vector<size_t> availableMoves)
{
	std::string algNotnDest;
	size_t indexDest;
#ifdef DEBUG
	std::cout << "Your available moves are: ";
	for (size_t ind = 0; ind < availableMoves.size(); ind++)
		std::cout << availableMoves[ind] << "  ";
	std::cout << '\n';
#endif
	deleteXLines(1);
	std::cout << "Enter the position you'd like to move: ";
	std::cout << "\033[K";

	while (true)
	{
		std::cin >> algNotnDest;
		indexDest = algNotToI(algNotnDest, board);

		for (size_t i{ 0 }; i < availableMoves.size(); i++)
		{
			if (indexDest == availableMoves[i])
				return indexDest;
		}
		deleteXLines(1);
		std::cout << "The position you entered isn't a valid destination. Please select another position: ";
	}
}

void turn(boards& board)
{
	static int turnCounter{ 1 };
	char playingTeam = (turnCounter % 2 != 0) ? 'W' : 'B';

	printBoard(board);
	std::cout << "It is turn " << turnCounter << ", ";

	if (playingTeam == 'W') 
	{
		std::cout << "white team's turn.";
	} else {
		std::cout << "black team's turn.";
	}
	if (turnCounter < 4)
		std::cout << " (Enter positions in algebraic notation form. Ex: a7, f2, etc.)";
	std::cout << '\n';
	size_t indexPos = getValidPieceIndex(board, playingTeam);
	piece selectedPiece = board.mainBoard[indexPos];
	size_t destination = getValidMove(board, selectedPiece.getPieceMoves(selectedPiece.name, indexPos, board));
	move(board, indexPos, destination, playingTeam);
	++turnCounter;
}

void play(boards& board)
{
	char winner{ ' ' };
	do
	{
		turn(board);
		winner = board.checkForWinner();
	} while (winner == ' ');
	printBoard(board);
	if (winner == 'W')
		std::cout << "The white team won!!!\033[K\n\n";
	if (winner == 'B')
		std::cout << "The black team won!!!\033[K\n\n";
}