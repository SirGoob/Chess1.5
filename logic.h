#pragma once
#include "boardOperations.h"

size_t getValidPieceIndex(const boards& board, char playingTeam);
size_t getValidMove(const boards& board, std::vector<size_t> availableMoves);
void turn(boards& board);
void play(boards& board);
