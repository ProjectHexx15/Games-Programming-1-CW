#pragma once
#include <iostream>
#include <string>
#include <array>
#include <vector>
#include "Game.h"
#include "GameWindow.h"
#include "ScreenBuffer.h"
#include "Alien.h"
#include "Barrier.h"
#include "Ground.h"
#include "Missile.h"
#include "Bullet.h"

// macros
#define GROUND 29
#define PLAYER 28
#define BARRIER 22
#define SPEED 20

class SpaceInvadersGame : public Game
{
public:

	// default constructor
	SpaceInvadersGame() : m_player(new Player()), alienDir(1), alienMoveCounter(0), alienMoveThreshold(20), playerLives(3) {}

	~SpaceInvadersGame()
	{
		delete m_player;
	}


	// overide base class game
	void initializeGame() override;
	void processInput() override;
	void updateGame() override;
	void checkCollision(int width, int height) override;
	void setGamePositions(int width, int height) override;
	void drawGame(int width, int height) override;
	void swapBuffers() override;
	void gameOver();

	int getWidth();
	int getHeight();

private:
	GameWindow m_gameWindow;
	Ground m_ground;
	Missile m_missile;
	std::vector<Bullet> m_alienBullets;
	Player* m_player;
	Alien m_aliens[20];
	ScreenBuffer m_frontBuffer, m_backBuffer, m_resetBuffer;
	std::vector<Barrier> m_barriers;

	int alienDir = 1; // 1 = right & -1 = left
	int alienMoveCounter = 0;
	int alienMoveThreshold = 20;
	int playerLives = 3;
	int score = 0;


	void setPlayerPosition();
	void setAlienPositions();
	void setBarrierPositions();
	void updateAliens();
	void aliensShoot();
	void createBuffers(int width, int height);
	void restartGame();

};
