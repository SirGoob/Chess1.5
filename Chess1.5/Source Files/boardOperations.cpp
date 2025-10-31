#include <iostream>
#include "boardOperations.h"
#include "utility.h"
#include "logic.h"
//#define DEBUG


 char boards::checkForWinner()
 {
	for (char i : whiteTeamsCapturedPieces)
	{
		if (i == 'K')
			return 'W';
	}

	for (char i : blackTeamsCapturedPieces)
	{
		if (i == 'K')
			return 'B';
	}
	return ' ';
}

 void move(boards& board, size_t piecePos, size_t destination, char playingTeam)
 {
	 piece selectedPiece = board.mainBoard[piecePos];

	 if (playingTeam == 'W') {
		 board.whiteTeamsCapturedPieces.push_back(board.mainBoard[destination].name);
	 }
	 else {
		 board.blackTeamsCapturedPieces.push_back(board.mainBoard[destination].name);
	 }
	 selectedPiece.moved = true;
	 board.mainBoard[destination] = selectedPiece;
	 board.mainBoard[piecePos] = piece();

	 if (selectedPiece.name == 'P')
	 {
		 size_t width = board.getWidth();
		 size_t boardSize = board.getSize();

		 bool shouldPromote = (selectedPiece.team == 'W' && destination < width) || (selectedPiece.team == 'B' && destination >= boardSize - width); 

		 if (shouldPromote)
		 {
			 char newPiece;
			 deleteXLines(1);
			 std::cout << "What would you like to promote your pawn to? (Q, R, B, H): ";

			 while (true)
			 {
				 std::cin >> newPiece;
				 newPiece = static_cast<char>(toupper(newPiece));

				 if (newPiece == 'Q' || newPiece == 'R' || newPiece == 'B' || newPiece == 'H')
					 break;

				 deleteXLines(1);
				 std::cout << "Invalid choice. Please enter Q, R, B, or H: ";
			 }

			 board.promotePawn(destination, newPiece);
		 }
	 }
 }

 void boards::promotePawn(size_t position, char newPieceType)
 {
	 switch (toupper(newPieceType))
	 {
	 case 'Q':
		 mainBoard[position].name = 'Q';
		 break;
	 case 'R':
		 mainBoard[position].name = 'R';
		 break;
	 case 'B':
		 mainBoard[position].name = 'B';
		 break;
	 case 'H':
		 mainBoard[position].name = 'H';
		 break;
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