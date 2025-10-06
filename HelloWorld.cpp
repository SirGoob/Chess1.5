#include <iostream>
#include <string>

#define DEBUG

char algebraicNotation[8] = { 'a','b','c','d','e','f','g','h' };

void buildRow(int width, int height) {

	// Keeps track of how many times the function has been runl
	static int algNotCount{ 0 };

	//adjusted width when translating into text
	const int textWidth{ 6 + ((width - 1) * 5) };

	// Well how would that work...
	if (height <= 0 || width <= 0)
	{
		std::cout << "Hmmmm... Hmmmm...\n";
		return;
	}


	// If the height is over 10, it isn't properly aligned. This gets the 
	// amount of spaces needed to properly align them IN THEORY. In practice
	// it would still be unaligned since... yknow. Bigger numbers wider. I can
	// find a way to fix it later, but for now I can request 8x8
	if (algNotCount == 0) {
		static int numSpaces{ 0 };
		int i = height;
		while (i > 0) {
			i /= 10;
			numSpaces++;
		}
		std::cout << numSpaces << "\n";
	}

	// Prints final dividing row and algebraic notation 
	if (algNotCount == height)
	{

		std::cout << "  ";
		for (int i = 0; i < textWidth; i++)
		{
			std::cout << "-";
		}
		std::cout << "\n";
		std::cout << " ";

		for (int i{ 0 }; i < width; i++)
		{
			std::cout << "    " << algebraicNotation[i];
		}
		std::cout << "\n";
		return;
	}

	// Prints dividing rows
	std::cout << "  ";
	for (int i = 0; i < textWidth; i++)
	{
		std::cout << "-";
	}
	std::cout << "\n";

	// Prints row number and pipes separating "squares"

	std::cout << height - algNotCount << " ";
	for (int i{ 0 }; i < textWidth; i++)
	{
		if ((i % 5) == 0) {
			std::cout << "|";
		}
		else {
			std::cout << " ";
		}
	}
	std::cout << "\n";

	algNotCount++;
}

class piece {
public:
	std::string name;

	bool promotable;
	bool unmoved;
};


void makeBoard(int width, int height) {
	for (int i{ 0 }; i <= height; i++) {
		buildRow(width, height);
	}
}



int main() {
	/*int width, height;
	std::cout << "How wide do you want the board? (max of 8): ";
	std::cin >> width;

	std::cout << "How tall do you want the board?: ";
	std::cin >> height;*/

	makeBoard(8, 8);
}