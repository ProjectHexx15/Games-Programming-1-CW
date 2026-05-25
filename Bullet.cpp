#include "Bullet.h"

void Bullet::fireBullet(Alien& a)
{
	if (!isActive)
	{
		// condition to fire bullet
		xPos = a.getXPos(); // match alien's x position
		yPos = a.getYPos() + 1; // shot below alien
		isActive = true;

	}

}

void Bullet::update()
{
	if (isActive)
	{
		if (this->yPos < 29) // if not reached bottom of the screen
		{
			yPos++; // move bullet down
		}
		else
		{
			isActive = false; // deactivate bullet if it reaches bottom
		}
	}
}