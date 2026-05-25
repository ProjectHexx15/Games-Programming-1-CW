#pragma once
#include <iostream>
#include <string>
#include <Windows.h>

class GameObject
{
public:
	// default constructor
	GameObject() {};

	// parameterized constructor
	GameObject(int x) : xPos(x), yPos(0) {};

	// destructor
	~GameObject() {};

	// overidden by derived classes
	virtual void update() {};
	virtual void Draw() {};

	int getXPos() { return this->xPos; };
	int getYPos() { return this->yPos; };

	void setXPos(int x) { this->xPos = x; };
	void setYPos(int y) { this->yPos = y; };

protected:
	int xPos;
	int yPos;

};
