#include "pieces.h"
#include <stdio.h>
#include<cmath>

#define DEBUG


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
bool modifyMoves( size_t i,char iPieceTeam, char chosenPieceTeam, std::vector<size_t> &moves)
{
	if (iPieceTeam != ' ') {
		if (iPieceTeam == chosenPieceTeam) {
			return true;
		} else {
			moves.push_back(i);
			return true;
		}
	} else {
		moves.push_back(i);
	}
	return false;
}

//Retrieves all available moves to a rook from a given square
std::vector<size_t> piece::rookMove(int width, size_t piecePos, const std::vector<piece>& boardState)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << boardState[piecePos].name << "' in it" << '\n';
#endif
	std::vector<size_t> openSpots;
	auto boardSize = boardState.capacity();
	size_t difference = piecePos % width;

	//up:
	for (size_t i = piecePos - width; i > 0; i -= width) {
		if ((piecePos < width) || (i > boardSize))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, openSpots))
			break;
	}

	//down:
	for (size_t i = piecePos + width; i < boardSize; i += width) {
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, openSpots))
			break;
	}

	//left:
	for (size_t i = piecePos - 1; i >= piecePos - difference; i--) {
		if (piecePos == 0)
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, openSpots))
			break;
	}

	//right:
	for (size_t i = piecePos + 1; i < piecePos + width - difference; i++) {
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, openSpots))
			break;
	}

#ifdef DEBUG
	std::cout << "The available moves for a rook from this spot are: ";
	for (auto i : openSpots)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (openSpots.empty()) {
		std::cout << "There are no available moves for the rook from here.\n";
	}
    return openSpots;
}

//Retrieves all available moves to a bishop from a given square
std::vector<size_t> piece::bishopMove(int width, size_t piecePos, const std::vector<piece>& boardState)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << boardState[piecePos].name << "' in it" << '\n';
#endif
	auto boardSize = boardState.capacity();

	std::vector<size_t> openSpots;
	size_t chosenPieceRow = piecePos / width + 1;
	size_t prospectiveRow = chosenPieceRow;
	size_t iPieceRow;
	
	//Top Left Diagonal:
	for (size_t i = piecePos - width - 1; i > 0; i = i - width - 1) 
	{
		iPieceRow = i / width +1;
		prospectiveRow -= 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, openSpots))
			break;
	}
	
	prospectiveRow = chosenPieceRow;

	//Top Right Diagonal:
	for (size_t i = piecePos - width + 1; i < boardSize; i = i - width + 1) 
	{
		iPieceRow = i / width +1;
		prospectiveRow -= 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, openSpots))
			break;
	}
	
	prospectiveRow = chosenPieceRow;

	//Bottom Right Diagonal:
	for (size_t i = piecePos + width + 1; i < boardSize; i = i + width + 1) 
	{
		iPieceRow = i / width + 1;
		prospectiveRow += 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, openSpots))
			break;
	}
	
	//Bottom Left Diagonal:
	prospectiveRow = chosenPieceRow;
	for (size_t i = piecePos + width - 1; i < boardSize; i = i + width - 1)
	{
		iPieceRow = i / width + 1;
		prospectiveRow += 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, openSpots))
			break;
	}

#ifdef DEBUG
	std::cout << "The available moves for a bishop from this spot are: ";
	for (auto i : openSpots)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (openSpots.empty()) {
		std::cout << "There are no available moves for the bishop from here.\n";
	}
	return openSpots;
}