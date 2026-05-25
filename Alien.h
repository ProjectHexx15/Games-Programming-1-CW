#pragma once
#include "GameObject.h"

class Alien : public GameObject
{
public:
	// default constructor
	Alien() : m_isActive(true), m_alienSpeed(0.1f) {};

	// destructor
	~Alien() {};

	// copy constructor
	Alien(const Alien& other);

	void setPosition(int x, int y);

	void Draw() override;
	void setActive(bool state);

	int getXPos() { return this->xPos; };
	int getYPos() { return this->yPos; };

	bool m_isActive;
	float m_alienSpeed;

private:

	bool m_hitEdge = false;



};
