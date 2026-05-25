#pragma once
#include "GameObject.h"
#include "Alien.h"

class Bullet : public GameObject
{
public:
	Bullet() : isActive(false) {}
	Bullet(int x, int y) : isActive(true) { this->setXPos(x); this->setYPos(y); }

	void fireBullet(Alien& a);
	void update();
	void setActive(bool state) { this->isActive = state; }
	bool getState() { return this->isActive; }


	bool isActive;
};
