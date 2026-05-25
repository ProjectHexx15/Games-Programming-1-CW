#pragma once
#include "GameObject.h"
#include <vector>

struct Position
{
	int x, y;
};


class Snake
{
public:

	std::vector<Position> body;
	int dirX = 1;
	int dirY = 0;

	void move(bool grow);
	void setDirection(int dx, int dy);
	// initial snake constructor

	Snake(int startX, int startY, int dx = 1, int dy = 0, int initialLength = 3)
	{
		// initial direction values
		dirX = dx;
		dirY = dy;

		// initial snake length - starts 3
		for (int i = 0; i < initialLength; i++)
		{
			body.push_back({ startX - i, startY });
		}
	}


};
