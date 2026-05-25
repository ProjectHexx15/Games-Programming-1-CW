#include <iostream>
#include <limits>
#define NOTMINMAX // to prevent windows.h from defining min and max macros
#include <windows.h>   // for SetConsoleCursorPosition
#include "GameSource.h"
#include "SpaceInvadersGame.h"
#include "SnakeGame.h"
#include <ctime>

// helper function to move the cursor
void setCursorPosition(int x, int y)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(hConsole, pos);
}

int main()
{
    GameSource engine;
	bool menuRunning = true;
    srand(time(nullptr));


    while (menuRunning)
    {
        int choice;
        std::cout << "               Amie's Coursework                  \n";
        std::cout << "--------------------------------------------------\n";
        std::cout << "Choose one of the following options:\n";
        std::cout << "1. Space Invaders\n";
        std::cout << "2. Snake\n";
        std::cout << "3. Quit\n";
        std::cout << "--------------------------------------------------\n";
        std::cout << "\n ";
        std::cout << "Your Selection: ";
        std::cin >> choice;

        if (choice == 1)
        {
            bool running = true;
            while (running)
            {
                // create a new game instance
                engine.setGame(new SpaceInvadersGame());

                // run until the game is over
                engine.gameLoop();

                engine.getCurrentGame()->gameOver();
                // redraw game over screen
                engine.getCurrentGame()->drawGame( engine.getCurrentGame()->getWidth(), engine.getCurrentGame()->getHeight());
                char option;
  
                while (true)
                {
                    setCursorPosition(0, engine.getCurrentGame()->getHeight() + 2);
 

                    if (!(std::cin >> option))  // check if input succeeded
                    {
                        std::cin.clear(); // clear error flags
                        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // discard bad input
                        std::cout << "Invalid input. Please press R or Q.\n";
                        continue;
                    }

                    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // discard rest of line

                    if (option == 'r' || option == 'R')
                    {
                        break; // restart
                    }
                    else if (option == 'q' || option == 'Q')
                    {
                        running = false; // quit
                        break;
                    }
                    else
                    {
                        std::cout << "Invalid input. Please press R or Q.\n";
                    }
                }

            }
        }
        else if (choice == 2)
        {
            bool running = true;
            while (running)
            {
                // create a new game instance
                engine.setGame(new SnakeGame());

                // run until the game is over
                engine.gameLoop();

                engine.getCurrentGame()->gameOver();
                // redraw game over screen
                engine.getCurrentGame()->drawGame(engine.getCurrentGame()->getWidth(), engine.getCurrentGame()->getHeight());
                char option;


                while (true)
                {
                    setCursorPosition(0, engine.getCurrentGame()->getHeight() + 2);

                    if (!(std::cin >> option))  // check if input succeeded
                    {
                        std::cin.clear(); // clear error flags
                        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // discard bad input
                        std::cout << "Invalid input. Please press R or Q.\n";
                        continue;
                    }

                    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // discard rest of line

                    if (option == 'r' || option == 'R')
                    {
                        break; // restart
                    }
                    else if (option == 'q' || option == 'Q')
                    {
                        running = false; // quit
                        break;
                    }
                    else
                    {
                        std::cout << "Invalid input. Please press R or Q.\n";
                    }
                }

            }
        }
        else if (choice == 3)
        {
			menuRunning = false;
        }
        else
        {
            std::cout << "Invalid choice. Only 1, 2, or 3 are allowed.\n";
        }

        
    }

    return 0;

   
}
