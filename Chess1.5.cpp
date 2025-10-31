#include <iostream>
#include <string>
#include <vector>
#include "pieces.h"
#include "boardOperations.h"
#include "utility.h"
#include "logic.h"

int main() {
	boards board = standardBoard();
	play(board);
}