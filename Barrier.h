#pragma once
#include "GameObject.h"

class Barrier : public GameObject
{
public:
	// default constructor
	Barrier() : isActive(true) {};

	// copy constructor
	Barrier(const Barrier& other) : isActive(other.isActive) {};

	// destructor
	~Barrier() {};

	void setPosition(int x, int y);
	int getXPos();
	int getYPos();

	void setState(bool in) { isActive = in; };
	bool getState() { return isActive; };

	bool isActive;

private:
	static int x;

};
