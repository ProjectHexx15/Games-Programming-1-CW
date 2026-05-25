#pragma once
#include <iostream>
#include <windows.h>

using namespace std;

class GameWindow
{
public:
	// defeault constructor
	GameWindow() {};

	void setWindow(int width, int height);
	void setCursorPosition(int x, int y);

	int getWidth() { return this->width; }

	int getHeight() { return this->height; }

private:
	int width, height;
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	// handle to console output
};

