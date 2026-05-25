#pragma once
#include "GameObject.h"

class Food : GameObject
{
public:
	Food() :isActive(false) {};

	void setActive(bool state) { this->isActive = state; }
	bool getState() { return this->isActive; }

	void setPosition(int x, int y);
	int getXPos();
	int getYPos();
	bool isActive;




};
