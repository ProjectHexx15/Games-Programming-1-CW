#include "Barrier.h"
int Barrier::x;

void Barrier::setPosition(int x, int y)
{
	this->xPos = x;
	this->yPos = y;
}

int Barrier::getXPos()
{
	return this->xPos;
}

int Barrier::getYPos()
{
	return this->yPos;
}