#include "GameWindow.h"

void GameWindow::setWindow(int width, int height) {

	// using the same name (this -> to get ensure using correct "width/height")
	this->width = width;
	this->height = height;

	SMALL_RECT windowSize = { 10, 10, width + 20, height + 20 }; // creates a small rectangle that will be used to set the window size
	if (!SetConsoleWindowInfo(hConsole, TRUE, &windowSize)) // if unable to set window
	{
		cout << "SetConsoleWindowInfo failed with error " << GetLastError() << endl; // send an error message
	}

	if (!SetConsoleTitle(L"Space Invaders")) // if unable to set title
	{
		cout << "SetConsoleTitle failed with error " << GetLastError() << endl; // send error message
	}

#pragma region hideCursor
	// retrieves cursor settings and hides the cursor

	HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO	cursorInfo;
	GetConsoleCursorInfo(out, &cursorInfo);
	cursorInfo.bVisible = false;
	SetConsoleCursorInfo(out, &cursorInfo);
#pragma endregion

#pragma region changeFont
	// doubles the font sizes and applys these settings
	CONSOLE_FONT_INFOEX cfi = { sizeof(cfi) };

	HANDLE hcsb = CreateFileA("CONOUT$", GENERIC_WRITE | GENERIC_READ,
		FILE_SHARE_WRITE, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);

	GetCurrentConsoleFontEx(hcsb, FALSE, &cfi);

	cfi.dwFontSize.X *= 2;
	cfi.dwFontSize.Y *= 2;

	SetCurrentConsoleFontEx(hcsb, FALSE, &cfi);

#pragma endregion

}

void GameWindow::setCursorPosition(int x, int y)
{
	// moves the cursor to a specific pos
	static const HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
	std::cout.flush();
	COORD coord = { (SHORT)x, (SHORT)y };
	SetConsoleCursorPosition(hOut, coord);
}

