#include "Snake.h"

void Snake::move(bool grow = false)
{
	// stores current head position
	Position head = body.front();

	// calculate the next position of the head
	Position newHead = { head.x + dirX, head.y + dirY };

	// insert new head at the front of the snake
	body.insert(body.begin(), newHead);

	if (!grow) // if the snake NOT eat
	{
		body.pop_back(); // remove the tail, adding head - keeps same snake size
	}



}

void Snake::setDirection(int dx, int dy)
{
	// only allow change if the direction is not the opposite - so the player cant turn around and kts
	if (!(dx == -dirX && dy == -dirY))
	{
		// change direction
		dirX = dx;
		dirY = dy;
	}
}