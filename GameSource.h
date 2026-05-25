#pragma once

#include "Game.h"
#include "GameWindow.h"
#include <iostream>

enum gameState
{
	StartScreen,
	Gameplay,
	Exit

};

class GameSource
{
private:
	Game* m_currentGame; // points to the currently active game - so that different games can be selected
	GameWindow m_gameWindow;
	gameState gS;

public:
	GameSource();
	~GameSource();

	void setGame(Game* game);
	void setGameState(gameState state);
	void swapBuffers();
	void gameLoop();

	Game* getCurrentGame() {return m_currentGame;}


};
