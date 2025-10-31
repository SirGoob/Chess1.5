#include <iostream>
#include <cmath>
#include "utility.h"
#include "pieces.h"
#include "boardOperations.h"
//#define DEBUG

//Retrieves all available moves to a Rook from a given square
std::vector<size_t> piece::rookMoveList(size_t piecePos, const boards &board)
{
    const size_t width = board.getWidth();
#ifdef DEBUG
    std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << board.mainBoard[piecePos].name << "' in it" << '\n';
#endif
    std::vector<size_t> moveList;
    auto boardSize = board.mainBoard.capacity();
    size_t difference = piecePos % width;

    // up:
    for (size_t i = piecePos - width; i >= 0; i -= width) { // I genuienly have no clue how this would loop infinitely unless width is 0, which it can't be... ignore that warning.
        if ((piecePos < width) || (i > boardSize))
            break;
        if (modifyMoves(i, board.mainBoard[i].team, board.mainBoard[piecePos].team, moveList))
            break;
    }

    // down:
    for (size_t i = piecePos + width; i < boardSize; i += width) {
        if (modifyMoves(i, board.mainBoard[i].team, board.mainBoard[piecePos].team, moveList))
            break;
    }

    // left:
    for (size_t i = piecePos - 1; i >= piecePos - difference; i--) {
        if (piecePos == 0)
            break;
        if (modifyMoves(i, board.mainBoard[i].team, board.mainBoard[piecePos].team, moveList))
            break;
    }

    //right:
    for (size_t i = piecePos + 1; i < piecePos + width - difference; i++) {
        if (modifyMoves(i, board.mainBoard[i].team, board.mainBoard[piecePos].team, moveList))
            break;
    }

#ifdef DEBUG
	std::cout << "The available moves for a Rook from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';

	if (moveList.empty()) {
		std::cout << "There are no available moves for the Rook from here.\n";
	}
#endif
	return moveList;
}

//Retrieves all available moves to a Knight from a given square
std::vector<size_t> piece::knightMoveList(size_t piecePos, const boards &board)
{
	size_t width = board.getWidth();
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << board.mainBoard[piecePos].name << "' in it" << '\n';
#endif
	auto boardSize = board.mainBoard.capacity();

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
		if ((prospectiveRow == ((piecePos - vertOffset) - 1) / width + 1) && sameTeamCheck(piecePos, (piecePos - vertOffset) - 1, board.mainBoard))
			moveList.push_back((piecePos - vertOffset) - 1);
		if (prospectiveRow == ((piecePos - vertOffset) + 1) / width + 1 && sameTeamCheck(piecePos, (piecePos - vertOffset) + 1, board.mainBoard))
			moveList.push_back((piecePos - vertOffset) + 1);
		prospectiveRow += 2;
	}

	// Rightward
	if (chosenPieceCol < width - 2)
	{
		if (((piecePos + horizOffset) + width < boardSize) && sameTeamCheck(piecePos, (piecePos + horizOffset) + width, board.mainBoard))
			moveList.push_back((piecePos + horizOffset) + width);
		if ((piecePos + horizOffset) >= width)
		{
			if (((piecePos + horizOffset) - width >= 0) && sameTeamCheck(piecePos, (piecePos + horizOffset) - width, board.mainBoard))
				moveList.push_back((piecePos + horizOffset) - width);
		}
	}

	// Downward
	if (chosenPieceRow < boardSize/width - 1)
	{
		prospectiveRow += 2;
		if ((prospectiveRow == ((piecePos + vertOffset) - 1) / width + 1) && sameTeamCheck(piecePos, (piecePos + vertOffset) - 1, board.mainBoard))
			moveList.push_back((piecePos + vertOffset) - 1);
		if (prospectiveRow == ((piecePos + vertOffset) + 1) / width + 1 && sameTeamCheck(piecePos, (piecePos + vertOffset) + 1, board.mainBoard))
			moveList.push_back((piecePos + vertOffset) + 1);
	}

	// Leftward
	if (chosenPieceCol > 1)
	{
		if (((piecePos - horizOffset) + width < boardSize) && sameTeamCheck(piecePos, (piecePos - horizOffset) + width, board.mainBoard))
			moveList.push_back((piecePos - horizOffset) + width);
		if ((piecePos - horizOffset) >= width)
		{
			if (((piecePos - horizOffset) - width > 0) && sameTeamCheck(piecePos, (piecePos - horizOffset) - width, board.mainBoard))
				moveList.push_back((piecePos - horizOffset) - width);
		}
	}


#ifdef DEBUG
	std::cout << "The available moves for a Knight from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';

	if (moveList.empty()) {
		std::cout << "There are no available moves for the Knight from here.\n";
	}
#endif
	return moveList;
}

//Retrieves all available moves to a Bishop from a given square
std::vector<size_t> piece::bishopMoveList(size_t piecePos, const boards &board)
{
	const size_t width = board.getWidth();
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << board.mainBoard[piecePos].name << "' in it" << '\n';
#endif
	auto boardSize = board.mainBoard.capacity();

	std::vector<size_t> moveList;
	size_t chosenPieceRow = piecePos / width + 1;
	size_t prospectiveRow = chosenPieceRow;
	size_t iPieceRow;

	//Top Left Diagonal:
	prospectiveRow = chosenPieceRow;
	for (size_t i = piecePos - width - 1; i >= 0; i = i - width - 1)
	{
		iPieceRow = i / width + 1;
		prospectiveRow -= 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, board.mainBoard[i].team, board.mainBoard[piecePos].team, moveList))
			break;
	}

	//Top Right Diagonal:
	prospectiveRow = chosenPieceRow;
	for (size_t i = piecePos - width + 1; i < boardSize; i = i - width + 1)
	{
		iPieceRow = i / width + 1;
		prospectiveRow -= 1;
		if ((prospectiveRow != iPieceRow))
			break;
		if (modifyMoves(i, board.mainBoard[i].team, board.mainBoard[piecePos].team, moveList))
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
		if (modifyMoves(i, board.mainBoard[i].team, board.mainBoard[piecePos].team, moveList))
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
		if (modifyMoves(i, board.mainBoard[i].team, board.mainBoard[piecePos].team, moveList))
			break;
	}

#ifdef DEBUG
	std::cout << "The available moves for a Bishop from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';


	if (moveList.empty()) 
	{
		std::cout << "There are no available moves for the Bishop from here.\n";
	}
#endif
	return moveList;
}

//Retrieves all available moves to a Queen from a given square
std::vector<size_t> piece::queenMoveList(size_t piecePos, const boards &board)
{
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << board.mainBoard[piecePos].name << "' in it" << '\n';
#endif
	std::vector<size_t> bishop = bishopMoveList(piecePos, board);
	std::vector<size_t> rook = rookMoveList(piecePos, board);
	std::vector<size_t> moveList;
	moveList.insert(moveList.end(), bishop.begin(), bishop.end());
	moveList.insert(moveList.end(), rook.begin(), rook.end());


#ifdef DEBUG
	std::cout << "The available moves for a Queen from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';

	if (moveList.empty())
	{
		std::cout << "There are no available moves for the Queen from here.\n";
	}
#endif
	return moveList;
}

//Retrieves all available moves to a King from a given square
std::vector<size_t> piece::kingMoveList(size_t piecePos, const boards &board)
{
	const size_t width = board.getWidth();
#ifdef DEBUG
	std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << board.mainBoard[piecePos].name << "' in it" << '\n';
#endif
	size_t chosenPieceCol = piecePos % width;
	size_t chosenPieceRow = piecePos / width + 1;
	size_t boardSize = board.mainBoard.size();

	std::vector<size_t> moveList;

	// up
	if (chosenPieceRow != 1)
		modifyMoves(piecePos - width, board.mainBoard[piecePos - width].team, board.mainBoard[piecePos].team, moveList);
	// down
	if (chosenPieceRow != boardSize/width)
		modifyMoves(piecePos + width, board.mainBoard[piecePos + width].team, board.mainBoard[piecePos].team, moveList);

	// Left
	if (chosenPieceCol > 0)
		modifyMoves(piecePos - 1, board.mainBoard[piecePos - 1].team, board.mainBoard[piecePos].team, moveList);
	// Left Down	
	if (chosenPieceCol > 0 && chosenPieceRow < boardSize/width)
		modifyMoves(piecePos - 1 + width, board.mainBoard[piecePos - 1 + width].team, board.mainBoard[piecePos].team, moveList);
	// Left up
	if (chosenPieceCol > 0 && chosenPieceRow > 1)
		modifyMoves(piecePos - 1 - width, board.mainBoard[piecePos - 1 - width].team, board.mainBoard[piecePos].team, moveList);

	// right
	if (chosenPieceCol < width - 1)
		modifyMoves(piecePos + 1, board.mainBoard[piecePos + 1].team, board.mainBoard[piecePos].team, moveList);
	// Right down
	if(chosenPieceCol < width - 1 && chosenPieceRow < boardSize / width)
		modifyMoves(piecePos + 1 + width, board.mainBoard[piecePos + 1 + width].team, board.mainBoard[piecePos].team, moveList);
	// Right up
	if (chosenPieceCol < width - 1 && chosenPieceRow > 1)
		modifyMoves(piecePos + 1 - width, board.mainBoard[piecePos + 1 - width].team, board.mainBoard[piecePos].team, moveList);

#ifdef DEBUG
	std::cout << "The available moves for a King from this square are: ";
	for (auto i : moveList)
		std::cout << i << ' ' << ' ';
	std::cout << '\n';


	if (moveList.empty())
	{
		std::cout << "There are no available moves for the King from here.\n";
	}
#endif
	return moveList;
}

//Retrieves all available moves to a Pawn from a given square
std::vector<size_t> piece::pawnMoveList(size_t piecePos, const boards &board)
{
    const size_t width = board.getWidth();
#ifdef DEBUG
    std::cout << "The index of the chosen piece is: " << piecePos << " which has piece '" << board.mainBoard[piecePos].name << "' in it" << '\n';
#endif
    std::vector<size_t> moveList;
    size_t boardSize = board.mainBoard.size();
    char team = board.mainBoard[piecePos].team;
    if (team == 'B')
    {
        size_t oneRowFwd = piecePos + width;
        size_t twoRowFwd = piecePos + (width * 2);
        size_t col = piecePos % width;

        if (oneRowFwd < boardSize)
		{
			if (board.mainBoard[oneRowFwd].team == ' ') 
			{
                moveList.push_back(oneRowFwd);
				// forward two if unmoved (starting position)
				if (!board.mainBoard[piecePos].moved && twoRowFwd < boardSize && board.mainBoard[twoRowFwd].team == ' ')
                    moveList.push_back(twoRowFwd);
            }

            if (col > 0) {
                size_t left = oneRowFwd - 1;
                if (left < boardSize && board.mainBoard[left].team != ' ' && board.mainBoard[left].team != team)
                    moveList.push_back(left);
            }
            if (col + 1 < width) 
			{
                size_t right = oneRowFwd + 1;
                if (right < boardSize && board.mainBoard[right].team != ' ' && board.mainBoard[right].team != team)
                    moveList.push_back(right);
            }
        }
    }

    if (team == 'W')
    {
        if (piecePos >= width) {
            size_t oneRowFwd = piecePos - width;
            size_t twoRowFwd = piecePos - (width * 2);
            size_t col = piecePos % width;

            if (board.mainBoard[oneRowFwd].team == ' ') {
                moveList.push_back(oneRowFwd);
                // forward two if unmoved (starting position)
                if (!board.mainBoard[piecePos].moved && piecePos >= width * 2 && board.mainBoard[twoRowFwd].team == ' ')
                    moveList.push_back(twoRowFwd);
            }

            if (col > 0) {
                size_t left = oneRowFwd - 1;
                if (left < boardSize && board.mainBoard[left].team != ' ' && board.mainBoard[left].team != team)
                    moveList.push_back(left);
            }
            if (col + 1 < width) {
                size_t right = oneRowFwd + 1;
                if (right < boardSize && board.mainBoard[right].team != ' ' && board.mainBoard[right].team != team)
                    moveList.push_back(right);
            }
        }
    }

#ifdef DEBUG
    std::cout << "The available moves for a Pawn from this square are: ";
    for (auto i : moveList)
        std::cout << i << ' ' << ' ';
    std::cout << '\n';

    if (moveList.empty()) {
        std::cout << "There are no available moves for the Pawn from here.\n";
    }
#endif
	return moveList;
}

std::vector<size_t> piece::getPieceMoves(char pieceName, size_t piecePos, const boards &board)
{
	std::vector<size_t> nothin;
	switch (pieceName) {
	case ('P'):
#ifdef DEBUG
		std::cout << "pawn\n";
#endif
		return pawnMoveList(piecePos, board);
	case ('Q'):
#ifdef DEBUG
		std::cout << "queen\n";
#endif
		return queenMoveList(piecePos, board);
	case ('H'):
#ifdef DEBUG
		std::cout << "horsie\n";
#endif
		return knightMoveList(piecePos, board);
	case ('R'):
#ifdef DEBUG
		std::cout << "rook\n";
#endif
		return rookMoveList(piecePos, board);
	case('B'):
#ifdef DEBUG
		std::cout << "bishop\n";
#endif
		return bishopMoveList(piecePos, board);
	case('K'):
#ifdef DEBUG
		std::cout << "king\n";
#endif
		return kingMoveList(piecePos, board);
	default:
		std::cout << "You've selected an empty square.\n";
		}
	return nothin;
}

