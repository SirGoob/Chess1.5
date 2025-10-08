#include <iostream>
#include <string>
#include <vector>
#include "pieces.h"
#include "boardOperations.h"


#define DEBUG




int main() {
	/*int width, height;
	std::cout << "How wide do you want the board? (max of 8): ";
	std::cin >> width;

	std::cout << "How tall do you want the board?: ";
	std::cin >> height;*/

	//makeBoard(8, 8);
	generateStandard();
	/*std::vector<int> test{1 ,2, 3};
	std::cout << test.size() << '\n';
	std::cout << test.capacity() << '\n';

	for (int i = 0; i < test.size(); i++) 
		std::cout << test[static_cast<size_t>(i)] << ", ";

	std::cout << '\n';
	test.at(0) = 4;

	for (int i = 0; i < test.size(); i++)
		std::cout << test[static_cast<size_t>(i)] << ", ";

	std::cout << '\n' << test.size() << '\n';
	std::cout << test.capacity() << '\n';*/

}