#pragma once
#include <string_view>
#include <vector>
#include "boardOperations.h"

void deleteXLines(size_t x);
size_t algNotToI(std::string_view pos, const boards& board);
void printBoard(const boards& board);
bool sameTeamCheck(size_t chosenPiecePos, size_t indexPiecePos, const std::vector<piece>& boardState);
bool modifyMoves(size_t i, char iPieceTeam, char chosenPieceTeam, std::vector<size_t>& moves);