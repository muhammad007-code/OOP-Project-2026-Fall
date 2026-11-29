// ============================================================================
// main.cpp - Main file of THE LOCKER HEIST
// Starts the game and controls the main game loop.
// ============================================================================

#include "heist.h"

int main()
{
    // Select a random culprit for the game
    srand(time(0));

    // Initialize console settings
    Console::init();

    // Create score board object
    ScoreBoard board("leader/scoreBoard.txt");

    // Get the GameEngine object
    GameEngine& engine = GameEngine::getInstance();

    // Connect score board with game engine
    engine.setScoreBoard(&board);

    // Display the game starting screen
    engine.showSplash();

    // Run the game until the player exits
    while (engine.getState() != GameState::Exit)
    {
        try
        {
            engine.step();
        }
        catch (const GameException& e)
        {
            // Handle errors related to the game
            engine.handleGameException(e);
        }
        catch (...)
        {
            // Handle any unexpected error
            Console::message("HEIST ERROR: Something went wrong.", COLOR_BAD);
            break;
        }
    }

    // Release game engine memory
    GameEngine::destroyInstance();

    // Reset console settings
    Console::resetColor();

    return 0;
}