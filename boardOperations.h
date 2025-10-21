#pragma once


void makeBoard(int width, int height, std::vector<piece> boardState);
std::vector<piece> generateStandard();
int algNotToI(std::string_view pos, int width);