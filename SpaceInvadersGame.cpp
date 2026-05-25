#include "SpaceInvadersGame.h"
#include <iostream>



void SpaceInvadersGame::initializeGame()
{
	m_gameWindow.setWindow(80, 30);
	createBuffers(80, 30);
	setPlayerPosition();
	setAlienPositions();
	setBarrierPositions();

}

int SpaceInvadersGame::getWidth() { return m_gameWindow.getWidth(); }
int SpaceInvadersGame::getHeight() { return m_gameWindow.getHeight(); }


void SpaceInvadersGame::processInput()
{

	m_player->update();
	m_missile.fireMissile(*m_player);
}

void SpaceInvadersGame::updateGame()
{

	m_missile.update();

	if(rand() % 100 < 3) // 3% chance each frame
	{
		aliensShoot();
	}

	for (auto &alienBullet : m_alienBullets)
	{
		alienBullet.update();
	}

	// remove inactive alien bullets
	m_alienBullets.erase(std::remove_if(m_alienBullets.begin(), m_alienBullets.end(),
		[](const Bullet& bullet) { return !bullet.isActive; }), m_alienBullets.end());
	


	updateAliens();

	checkCollision(getWidth(), getHeight());

}

void SpaceInvadersGame::restartGame()
{
	playerLives = 3;
	isGameOver = false;

	alienDir = 1;
	alienMoveCounter = 0;
	alienMoveThreshold = 20;

	setPlayerPosition();
	setAlienPositions();
	setBarrierPositions();
	m_alienBullets.clear();
	m_missile.setActive(false);

	createBuffers(getWidth(), getHeight());

}


void SpaceInvadersGame::checkCollision(int width, int height)
{
	// bariers vs
	for (int i = 0; i < m_barriers.size(); i++)
	{
		// missile vs barriers
		if (m_barriers[i].getXPos() == m_missile.getXPos() && m_barriers[i].getYPos() == m_missile.getYPos())
		{
			m_barriers[i].setState(false);
			m_missile.setActive(false);
		}
		// bullet vs barriers

		for (auto& alienBullet : m_alienBullets)
		{
			if (alienBullet.isActive && m_barriers[i].getXPos() == alienBullet.getXPos() && m_barriers[i].getYPos() == alienBullet.getYPos())
			{
				m_barriers[i].setState(false);
				alienBullet.setActive(false);
			}
		}

	}

	// missile vs aliens
	for (int i = 0; i < 20; i++)
	{
		if (m_aliens[i].getXPos() == m_missile.getXPos() && m_aliens[i].getYPos() == m_missile.getYPos())
		{
			m_aliens[i].setActive(false);
			m_missile.setActive(false);
			score += 10;
		}

		if(m_aliens[i].getYPos() >= PLAYER) // alien reached player level
		{
			gameOver();
			isGameOver = true;
		}
	}

	// player vs bullet

	for (auto& alienBullet : m_alienBullets)
	{
		if (alienBullet.isActive && m_player->getXPos() == alienBullet.getXPos() && m_player->getYPos() == alienBullet.getYPos())
		{
			playerLives--;
			alienBullet.setActive(false);
			break;

		}

	}

	if (playerLives <= 0)
	{
		gameOver();
		isGameOver = true;
	}
	

}

void SpaceInvadersGame::gameOver()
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


void SpaceInvadersGame::setGamePositions(int width, int height)
{
	// loop through every cell and place each type of char onto back buffer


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

	for (int i = 0; i < height; i++)
	{
		for (int j = 0; j < width; j++)
		{
			for (int aNo = 0; aNo < 20; aNo++)
			{
				if ((m_aliens[aNo].getYPos() == i) && (m_aliens[aNo].getXPos() == j))
				{
					if (m_aliens[aNo].m_isActive)
					{
						m_backBuffer.setChar(m_aliens[aNo].getXPos(), m_aliens[aNo].getYPos(), 'X');
					}
				}
			}
		}

		if (i == (BARRIER))
		{
			for (int j = 0; j < width; j++)
			{
				for (unsigned int bNo = 0; bNo < m_barriers.size(); bNo++) // unsigned explain
				{
					if (m_barriers[bNo].getXPos() == j)
					{
						if (m_barriers[bNo].isActive)
						{
							m_backBuffer.setChar(m_barriers[bNo].getXPos(), BARRIER, '=');
						}
					}
				}
			}
		}

		if (i == (PLAYER))
		{
			for (int j = 0; j < width; j++)
				if (m_player->getXPos() == j)
				{
					m_backBuffer.setChar(m_player->getXPos(), PLAYER, '^');
				}
		}


		else if (i == (GROUND))
		{
			for (int j = 0; j < width; j++)
				m_backBuffer.setChar(j, GROUND, '-');
		}
	}

	if (m_missile.isActive)
	{
		m_backBuffer.setChar(m_missile.getXPos(), m_missile.getYPos(), '|');
	}

	for(auto& alienBullet : m_alienBullets)
	{
		if (alienBullet.isActive)
		{
			m_backBuffer.setChar(alienBullet.getXPos(), alienBullet.getYPos(), '!');
		}
	}

}

void SpaceInvadersGame::drawGame(int width, int height)
{
	if (isGameOver) // draw the back buffer only once for game over
	{
		for(int i = 0; i < height; i++)
		{
			for(int j = 0; j < width; j++)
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

void SpaceInvadersGame::setPlayerPosition()
{
	m_player->setXPos(15);
	m_player->setYPos(PLAYER);
}

void SpaceInvadersGame::setAlienPositions()
{
	for (int i = 0; i < 20; i++)
	{
		m_aliens[i].setPosition(i * 4, 1);
	}

}

void SpaceInvadersGame::aliensShoot()
{
	std::vector<int> activeAliens;
	for(int i = 0; i < 20; i++)
	{
		if(m_aliens[i].m_isActive)
		{
			activeAliens.push_back(i);
		}

		
	}

	if (!activeAliens.empty())
	{
		int index = activeAliens[rand() % activeAliens.size()];
		m_alienBullets.emplace_back(m_aliens[index].getXPos(), m_aliens[index].getYPos() + 1);
	}

}

void SpaceInvadersGame::setBarrierPositions()
{
	m_barriers.clear();
	m_barriers.reserve(20);

	for (int i = 0; i < 20; i++)
	{
		// adds twenty barriers to vector
		m_barriers.emplace_back(Barrier());
	}

	// spacing barriers 5 appart
	for (int i = 0; i < 5; i++)
	{
		m_barriers[i].setPosition(i + 10, BARRIER);
	}
	for (int i = 5; i < 10; i++)
	{
		m_barriers[i].setPosition(i + 25, BARRIER);
	}
	for (int i = 10; i < 15; i++)
	{
		m_barriers[i].setPosition(i + 40, BARRIER);
	}
	for (int i = 15; i < 20; i++)
	{
		m_barriers[i].setPosition(i + 55, BARRIER);
	}
}

void SpaceInvadersGame::updateAliens()
{
	alienMoveCounter++;

	// only move if counter reaches threshold vaLue
	if (alienMoveCounter < alienMoveThreshold)
	{
		return; // skip movement
	}

	// reset
	alienMoveCounter = 0;

	// to determine if revese movement or not
	bool edgeHit = false;

	// loop through aliens
	for (int i = 0; i < 20; i++)
	{
		if (m_aliens[i].m_isActive)
		{
			// update alien position horitontally
			m_aliens[i].setXPos(m_aliens[i].getXPos() + alienDir);

			// if alien touched either edge side
			if (m_aliens[i].getXPos() <= 0 || m_aliens[i].getXPos() >= 79)
			{
				// hit edge
				edgeHit = true;
			}
		}
	}

	if (edgeHit)
	{
		alienDir = -alienDir;

		// loop through aliens
		for (int i = 0; i < 20; i++)
		{
			if (m_aliens[i].m_isActive)
			{
				// move down a row
				m_aliens[i].setYPos(m_aliens[i].getYPos() + 1);
			}
		}

	}

	int remainingAliens = 0; // for now...

	for (int i = 0; i < 20; i++)
	{
		if (m_aliens[i].m_isActive)
		{
			remainingAliens++;
		}
	}

	// change threshold  based on remaining enemies - lower more faster
	if (remainingAliens < 5)
	{
		alienMoveThreshold = 5;
	}
	else if (remainingAliens < 10)
	{
		alienMoveThreshold = 10;
	}
	else if (remainingAliens < 15)
	{
		alienMoveThreshold = 15;
	}
	else
	{
		alienMoveThreshold = 20; // default value
	}

}

void SpaceInvadersGame::createBuffers(int width, int height)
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

void SpaceInvadersGame::swapBuffers()
{
	m_frontBuffer = m_backBuffer;
	m_backBuffer = m_resetBuffer;
}
