#include "Alien.h"

Alien::Alien(const Alien& other)
{
	std::cout << "copy of alien made" << std::endl;
}

void Alien::setPosition(int x, int y)
{
	xPos = x;
	yPos = y;
}

void Alien::setActive(bool state)
{
	this->m_isActive = state;
}

void Alien::Draw()
{
	std::cout << "X";
}

