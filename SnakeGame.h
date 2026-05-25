#pragma once
#include <iostream>
#include <string>
#include "GameWindow.h"
#include "Food.h"
#include "Snake.h"
#include "ScreenBuffer.h"
#include "Game.h"

class SnakeGame : public Game
{
public:
	SnakeGame() : snake(30, 12, 1, 0, 3), score(0) {};

	~SnakeGame() {};

	// overide base class game
	void initializeGame() override;
	void processInput() override;
	void updateGame() override;
	void checkCollision(int width, int height) override;
	void setGamePositions(int width, int height) override;
	void drawGame(int width, int height) override;
	void swapBuffers() override;

	void gameOver();
	void drawSnake();
	void createBuffers(int width, int height);

	int getWidth();
	int getHeight();


private:

	void placeFood(int width, int height);
	int score = 0;
	Food food;
	Snake snake{30, 12, 1, 0, 3}; // middle screenm moving right, length 3
	GameWindow m_gameWindow;
	ScreenBuffer m_frontBuffer, m_backBuffer, m_resetBuffer;
};
