#include "SnakeGame.h"
#include <iostream>


void SnakeGame::initializeGame()
{
	m_gameWindow.setWindow(60, 25);
	createBuffers(60, 25);
	placeFood(60, 25);
}

int SnakeGame::getWidth() { return m_gameWindow.getWidth(); }
int SnakeGame::getHeight() { return m_gameWindow.getHeight(); }


void SnakeGame::drawGame(int width, int height)
{
	if (isGameOver) // draw the back buffer only once for game over
	{
		for (int i = 0; i < height; i++)
		{
			for (int j = 0; j < width; j++)
			{
				m_gameWindow.setCursorPosition(j, i);
				std::cout << m_backBuffer.getChar(j, i);
			}
		}

		return; // skip normal drawing
	}

	// normal drawing of front buffer
	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			m_gameWindow.setCursorPosition(j, i);
			std::cout << m_frontBuffer.getChar(j, i);
		}
	}
}

void SnakeGame::updateGame()
{
	// check if the snake has eaten food - collided
	bool grow = (snake.body.front().x == food.getXPos() && snake.body.front().y == food.getYPos());
	snake.move(grow);

	// if food has been eaten
	if (grow)
	{
		// deactivate the food
		food.setActive(false);
		score += 10;
		placeFood(60, 25); // placing also activates the food
	}

	checkCollision(getWidth(), getHeight());

}

void SnakeGame::processInput()
{

	if (GetAsyncKeyState('W') & 0x8000)
	{
		snake.setDirection(0, -1);
	}
	else if (GetAsyncKeyState('S') & 0x8000)
	{
		snake.setDirection(0, 1);
	}
	else if (GetAsyncKeyState('A') & 0x8000)
	{
		snake.setDirection(-1, 0);
	}
	else if (GetAsyncKeyState('D') & 0x8000)
	{
		snake.setDirection(1, 0);
	}
}

void SnakeGame::checkCollision(int width, int height)
{
	Position head = snake.body.front();

	// check if head collides with wall

	if (head.x == 0 || head.x == width - 1 || head.y == 0 || head.y == height - 1)
	{
		isGameOver = true;
		gameOver();
	}

	// check collision with tail
	for (size_t i = 1; i < snake.body.size(); i++)
	{
		if (snake.body[i].x == head.x && snake.body[i].y == head.y)
		{
			isGameOver = true;
			gameOver();
		}
	}


}

void SnakeGame::setGamePositions(int width, int height)
{
	// clear back buffer
	m_backBuffer = m_resetBuffer;


	// draw border

	for (int i = 0; i < width; i++)
	{
		// draw top and bottom borders
		m_backBuffer.setChar(i, 0, '#');
		m_backBuffer.setChar(i, height - 1, '#');
	}

	for (int j = 0; j < height; j++)
	{
		// left and right borders
		m_backBuffer.setChar(0, j, '#');
		m_backBuffer.setChar(width - 1, j, '#');
	}

	drawSnake();

		if (food.isActive)
		{
			m_backBuffer.setChar(food.getXPos(), food.getYPos(), '*');
		}
	
}

void SnakeGame::drawSnake()
{
	// loop through each element in the snake body

	for (size_t i = 0; i < snake.body.size(); i++)
	{
		if (i == 0)
		{
			// draw head
			m_backBuffer.setChar(snake.body[i].x, snake.body[i].y, '@');
		}
		else
		{
			// draw body
			m_backBuffer.setChar(snake.body[i].x, snake.body[i].y, '0');
		}

	}
}

void SnakeGame::placeFood(int width, int height)
{
	int xpos, ypos;
	bool valid = false;


	while (!valid)
	{
		xpos = rand() % width;
		ypos = rand() % height;

		valid = true;

		for (auto& seg : snake.body)
		{
			if (seg.x == xpos && seg.y == ypos)
			{
				valid = false; // object is here try again
				break;
			}
		}

	}

	food.setPosition(xpos, ypos);
	food.setActive(true);

}

void SnakeGame::gameOver()
{
	// clear buffer
	m_backBuffer = m_resetBuffer;

	// draw border
	for (int i = 0; i < getWidth(); i++) {
		m_backBuffer.setChar(i, 0, '#');
		m_backBuffer.setChar(i, getHeight() - 1, '#');
	}
	for (int j = 0; j < getHeight(); j++) {
		m_backBuffer.setChar(0, j, '#');
		m_backBuffer.setChar(getWidth() - 1, j, '#');
	}

	// center messages
	std::string msg = " GAME OVER! ";
	std::string scoreMsg = " SCORE: " + std::to_string(score);
	std::string restartMsg = " Press R to Restart ";

	int midX = getWidth() / 2;
	int midY = getHeight() / 2;

	// draw centered text
	for (size_t i = 0; i < msg.size(); i++) {
		m_backBuffer.setChar(midX - msg.size() / 2 + i, midY, msg[i]);
	}
	for (size_t i = 0; i < scoreMsg.size(); i++) {
		m_backBuffer.setChar(midX - scoreMsg.size() / 2 + i, midY + 2, scoreMsg[i]);
	}
	for (size_t i = 0; i < restartMsg.size(); i++) {
		m_backBuffer.setChar(midX - restartMsg.size() / 2 + i, midY + 4, restartMsg[i]);
	}
}

void SnakeGame::createBuffers(int width, int height)
{
	m_frontBuffer = ScreenBuffer(width, height);
	m_backBuffer = ScreenBuffer(width, height);
	m_resetBuffer = ScreenBuffer(width, height);

	for (int i = 0; i < width; i++)
	{
		for (int j = 0; j < height; j++)
		{
			m_resetBuffer.setChar(i, j, ' ');
		}
	}

	m_frontBuffer = m_resetBuffer;
	m_backBuffer = m_resetBuffer;

}

void SnakeGame::swapBuffers()
{
	m_frontBuffer = m_backBuffer;
	m_backBuffer = m_resetBuffer;
}
