#include "GameSource.h"
#include "Game.h"

// constructor - no game loaded - loop starts at start menu
GameSource::GameSource() : m_currentGame(nullptr), gS(StartScreen) {}

// cleans up memeory when GameSource is destroyed
GameSource::~GameSource() { delete m_currentGame; }

// this function allows to swap between different games
void GameSource::setGame(Game* game)
{
	if (m_currentGame)
	{
		// delete the old game if one exists
		delete m_currentGame;
	}
	m_currentGame = game; // set new game

	if (m_currentGame)
	{
		m_currentGame->initializeGame(); // run its setup process
		gS = StartScreen;
	}


}

// updates the current game state
void GameSource::setGameState(gameState state)
{
	gS = state;
}

void GameSource::gameLoop()
{
	// run until exit state
	while (gS != Exit)
	{
		switch (gS)
		{
			case StartScreen:
			{
				gS = Gameplay;
				break;

		
			}

			case Gameplay:
			{
				if (m_currentGame)
				{
					int width = m_currentGame->getWidth();
					int height = m_currentGame->getHeight();

					m_currentGame->processInput(); // handle player input
					m_currentGame->updateGame(); // update gameplay
					m_currentGame->checkCollision(width, height);
					m_currentGame->setGamePositions(width, height);

					m_currentGame->swapBuffers(); // swap buffers for rendering
					m_currentGame->drawGame(width, height);

					// exit loop if game is over

					if(m_currentGame->getIsGameOver())
					{
						return;
					}


				}
				break;


			}


		}
	}

}
