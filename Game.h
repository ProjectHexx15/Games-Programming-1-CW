#pragma once

class Game
{
public:
	virtual ~Game() {}
	virtual void initializeGame() = 0;
	virtual void processInput() = 0;
	virtual void updateGame() = 0;
	virtual void checkCollision(int width, int height) = 0;
	virtual void setGamePositions(int width, int height) = 0;
	virtual void drawGame(int width, int height) = 0;
	virtual void swapBuffers() = 0;
	virtual int getWidth() = 0;
	virtual int getHeight() = 0;
	virtual void gameOver() = 0;	

	bool getIsGameOver() const { return isGameOver; }	
	void setIsGameOver(bool value) { isGameOver = value; }


protected:
	// only this game class and derived
	bool isGameOver = false;
};
