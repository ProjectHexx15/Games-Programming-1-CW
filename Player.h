#pragma once
#include "GameObject.h"

class Player : public GameObject
{
public:
	// constructor
	Player() : GameObject(10) {};

	void update() override;
};
