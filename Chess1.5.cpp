#include <iostream>
#include <string>
#include <vector>
#include "pieces.h"
#include "boardOperations.h"

int main() {
	/*int width, height;
	std::cout << "How wide do you want the board? (max of 8): ";
	std::cin >> width;

	std::cout << "How tall do you want the board?: ";
	std::cin >> height;*/

	makeBoard(8, 8, generateStandard());


}