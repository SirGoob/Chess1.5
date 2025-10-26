#include "pieces.h"
#include "boardOperations.h"
#include <stdio.h>
#include<cmath>

#define DEBUG

//void move(std::vector<piece> &boardState)
//{
//	std::string algNtnPos;
//	std::cout << "What piece would you like to move (input board position):";
//	std::cin >> algNtnPos;
//
//	int vectorPos = algNotToI(algNtnPos, static_cast<int>(boardState.capacity()));
//	piece selectedPiece = boardState[static_cast<size_t>(vectorPos)];
//
//	std::cout << "Where would you like to move the piece?";
//
//	return ;
//}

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

//Retrieves all available moves to a Rook from a given square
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
	std::cout << "The available moves for a Rook from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty()) {
		std::cout << "There are no available moves for the Rook from here.\n";
	}
	return moveList;
}

//Retrieves all available moves to a Knight from a given square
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
	if (chosenPieceCol < width - 2)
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
	if (chosenPieceRow < boardSize/width - 1)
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
	std::cout << "The available moves for a Knight from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty()) {
		std::cout << "There are no available moves for the Knight from here.\n";
	}
	return moveList;
}

//Retrieves all available moves to a Bishop from a given square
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
	std::cout << "The available moves for a Bishop from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty()) 
	{
		std::cout << "There are no available moves for the Bishop from here.\n";
	}
	return moveList;
}

//Retrieves all available moves to a Queen from a given square
std::vector<size_t> piece::queenMoveList(int width, size_t piecePos, const std::vector<piece>& boardState)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << boardState[piecePos].name << "' in it" << '\n';
#endif
	std::vector<size_t> bishop = bishopMoveList(width, piecePos, boardState);
	std::vector<size_t> rook = rookMoveList(width, piecePos, boardState);
	std::vector<size_t> moveList;
	moveList.insert(moveList.end(), bishop.begin(), bishop.end());
	moveList.insert(moveList.end(), rook.begin(), rook.end());


#ifdef DEBUG
	std::cout << "The available moves for a Queen from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty())
	{
		std::cout << "There are no available moves for the Queen from here.\n";
	}
	return moveList;

}

//Retrieves all available moves to a King from a given square
std::vector<size_t> piece::kingMoveList(int width, size_t piecePos, const std::vector<piece>& boardState)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << boardState[piecePos].name << "' in it" << '\n';
#endif
	size_t chosenPieceCol = piecePos % width;
	size_t chosenPieceRow = piecePos / width + 1;
	size_t boardSize = boardState.size();

	std::vector<size_t> moveList;

	// up
	if (chosenPieceRow != 1)
		modifyMoves(piecePos - width, boardState[piecePos - width].team, boardState[piecePos].team, moveList);
	// down
	if (chosenPieceRow != boardSize/width)
		modifyMoves(piecePos + width, boardState[piecePos + width].team, boardState[piecePos].team, moveList);

	// Left
	if (chosenPieceCol > 0)
		modifyMoves(piecePos - 1, boardState[piecePos - 1].team, boardState[piecePos].team, moveList);
	// Left Down	
	if (chosenPieceCol > 0 && chosenPieceRow < boardSize/width)
		modifyMoves(piecePos - 1 + width, boardState[piecePos - 1 + width].team, boardState[piecePos].team, moveList);
	// Left up
	if (chosenPieceCol > 0 && chosenPieceRow > 1)
		modifyMoves(piecePos - 1 - width, boardState[piecePos - 1 - width].team, boardState[piecePos].team, moveList);

	// right
	if (chosenPieceCol < width - 1)
		modifyMoves(piecePos + 1, boardState[piecePos + 1].team, boardState[piecePos].team, moveList);
	// Right down
	if(chosenPieceCol < width - 1 && chosenPieceRow < boardSize / width)
		modifyMoves(piecePos + 1 + width, boardState[piecePos + 1 + width].team, boardState[piecePos].team, moveList);
	// Right up
	if (chosenPieceCol < width - 1 && chosenPieceRow > 1)
		modifyMoves(piecePos + 1 - width, boardState[piecePos + 1 - width].team, boardState[piecePos].team, moveList);

#ifdef DEBUG
	std::cout << "The available moves for a King from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty())
	{
		std::cout << "There are no available moves for the King from here.\n";
	}
	return moveList;
}

//Retrieves all available moves to a Pawn from a given square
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
	std::cout << "The available moves for a Pawn from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';
#endif

	if (moveList.empty()) {
		std::cout << "There are no available moves for the Pawn from here.\n";
	}
	return moveList;
}