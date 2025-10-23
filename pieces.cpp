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

//Retrieves all available moves to a rook from a given square
std::vector<size_t> piece::rookMoveList(int width, size_t piecePos, const std::vector<piece>& boardState)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << boardState[piecePos].name << "' in it" << '\n';
#endif
	std::vector<size_t> moveList;
	auto boardSize = boardState.capacity();
	size_t difference = piecePos % width;

	//up:
	for (size_t i = piecePos - width; i > 0; i -= width) {
		if ((piecePos < width) || (i > boardSize))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, moveList))
			break;
	}

	//down:
	for (size_t i = piecePos + width; i < boardSize; i += width) {
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, moveList))
			break;
	}

	//left:
	for (size_t i = piecePos - 1; i >= piecePos - difference; i--) {
		if (piecePos == 0)
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, moveList))
			break;
	}

	//right:
	for (size_t i = piecePos + 1; i < piecePos + width - difference; i++) {
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, moveList))
			break;
	}

#ifdef DEBUG
	std::cout << "The available moves for a rook from this spot are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty()) {
		std::cout << "There are no available moves for the rook from here.\n";
	}
	return moveList;
}

//Retrieves all available moves to a bishop from a given square
std::vector<size_t> piece::bishopMoveList(int width, size_t piecePos, const std::vector<piece>& boardState)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << boardState[piecePos].name << "' in it" << '\n';
#endif
	auto boardSize = boardState.capacity();

	std::vector<size_t> moveList;
	size_t chosenPieceRow = piecePos / width + 1;
	size_t prospectiveRow = chosenPieceRow;
	size_t iPieceRow;

	//Top Left Diagonal:
	prospectiveRow = chosenPieceRow;
	for (size_t i = piecePos - width - 1; i > 0; i = i - width - 1)
	{
		iPieceRow = i / width + 1;
		prospectiveRow -= 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, moveList))
			break;
	}

	//Top Right Diagonal:
	for (size_t i = piecePos - width + 1; i < boardSize; i = i - width + 1)
	{
		iPieceRow = i / width + 1;
		prospectiveRow -= 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, moveList))
			break;
	}
	//Bottom Right Diagonal:
	prospectiveRow = chosenPieceRow;
	for (size_t i = piecePos + width + 1; i < boardSize; i = i + width + 1)
	{
		iPieceRow = i / width + 1;
		prospectiveRow += 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, moveList))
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
		if (modifyMoves(i, boardState[i].team, boardState[piecePos].team, moveList))
			break;
	}

#ifdef DEBUG
	std::cout << "The available moves for a bishop from this spot are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty()) {
		std::cout << "There are no available moves for the bishop from here.\n";
	}
	return moveList;
}

std::vector<size_t> piece::pawnMoveList(int width, size_t piecePos, const std::vector<piece>& boardState)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << boardState[piecePos].name << "' in it" << '\n';
#endif
	std::vector<size_t> moveList;

	if (boardState[piecePos].team == 'B')
	{
		size_t oneRowFwd = piecePos + width;
		size_t twoRowFwd = piecePos + (width * 2);
		if (boardState[oneRowFwd].team != 'B') {
			moveList.push_back(oneRowFwd);
			if ((boardState[oneRowFwd].team == ' ') && (boardState[piecePos].moved == false))
			{
				moveList.push_back(twoRowFwd);
			}
		}
	}

	if (boardState[piecePos].team == 'W')
	{
		size_t oneRowFwd = piecePos - width;
		size_t twoRowFwd = piecePos - (width * 2);
		if (boardState[oneRowFwd].team != 'W') {
			moveList.push_back(oneRowFwd);
			if ((boardState[oneRowFwd].team == ' ') && (boardState[piecePos].moved == false))
			{
				moveList.push_back(twoRowFwd);
			}
		}
	}

#ifdef DEBUG
	std::cout << "The available moves for a pawn from this spot are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty()) {
		std::cout << "There are no available moves for the pawn from here.\n";
	}
	return moveList;
}

std::vector<size_t> piece::knightMoveList(int width, size_t piecePos, const std::vector<piece>& boardState)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << boardState[piecePos].name << "' in it" << '\n';
#endif
	auto boardSize = boardState.capacity();

	std::vector<size_t> moveList;
	size_t chosenPieceRow = piecePos / width + 1;
	size_t chosenPieceCol = piecePos % width;
	size_t prospectiveRow = chosenPieceRow;

	size_t vertOffset = static_cast<size_t>(width * 2);
	size_t horizOffset = 2;

	// Upward
	if (chosenPieceRow > 2)
	{
		prospectiveRow -= 2;
		if ((prospectiveRow == ((piecePos - vertOffset) - 1) / width + 1) && sameTeamCheck(piecePos, (piecePos - vertOffset) - 1, boardState))
			moveList.push_back((piecePos - vertOffset) - 1);
		if (prospectiveRow == ((piecePos - vertOffset) + 1) / width + 1 && sameTeamCheck(piecePos, (piecePos - vertOffset) + 1, boardState))
			moveList.push_back((piecePos - vertOffset) + 1);
		prospectiveRow += 2;
	}

	// Rightward
	if (chosenPieceCol < 6)
	{
		if (((piecePos + horizOffset) + width < boardSize) && sameTeamCheck(piecePos, (piecePos + horizOffset) + width, boardState))
			moveList.push_back((piecePos + horizOffset) + width);
		if ((piecePos + horizOffset) >= width)
		{
			if (((piecePos + horizOffset) - width >= 0) && sameTeamCheck(piecePos, (piecePos + horizOffset) - width, boardState))
				moveList.push_back((piecePos + horizOffset) - width);
		}
	}

	// Downward
	if (chosenPieceRow < 7)
	{
		prospectiveRow += 2;
		if ((prospectiveRow == ((piecePos + vertOffset) - 1) / width + 1) && sameTeamCheck(piecePos, (piecePos + vertOffset) - 1, boardState))
			moveList.push_back((piecePos + vertOffset) - 1);
		if (prospectiveRow == ((piecePos + vertOffset) + 1) / width + 1 && sameTeamCheck(piecePos, (piecePos + vertOffset) + 1, boardState))
			moveList.push_back((piecePos + vertOffset) + 1);
	}

	// Leftward
	if (chosenPieceCol > 1)
	{
		if (((piecePos - horizOffset) + width < boardSize) && sameTeamCheck(piecePos, (piecePos - horizOffset) + width, boardState))
			moveList.push_back((piecePos - horizOffset) + width);
		if ((piecePos - horizOffset) >= width)
		{
			if (((piecePos - horizOffset) - width > 0) && sameTeamCheck(piecePos, (piecePos - horizOffset) - width, boardState))
				moveList.push_back((piecePos - horizOffset) - width);
		}
	}


#ifdef DEBUG
	std::cout << "The available moves for a bishop from this spot are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty()) {
		std::cout << "There are no available moves for the bishop from here.\n";
	}
	return moveList;
}
