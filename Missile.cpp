#include "Missile.h"

void Missile::fireMissile(Player& p)
{
	if (!isActive)
	{
		if (GetKeyState(32) & 0x8000) // spacebar
		{
			xPos = p.getXPos(); //match player horizontal pos
			yPos = p.getYPos() - 1; // missile above the player
			isActive = true;

		}
	}
}

void Missile::update()
{
	if (isActive)
	{
		if (this->yPos > 0) // if not reached end of screen
		{
			yPos--; // move missile up
		}
		else
		{
			isActive = false; // deactivate if reached end
		}
	}
}