#include "Player.h"

void Player::update()
{
	if (GetKeyState(65) & 0x8000) // checks if A is pressed
	{
		if (xPos > 1) // if player not at the far left
		{
			xPos--; // move left
		}
	}
	else if (GetKeyState(68) & 0x8000) //check if D is pressed
	{
		if (xPos < 79) // if not reached far right
		{
			xPos++; // move right
		}
	}

}