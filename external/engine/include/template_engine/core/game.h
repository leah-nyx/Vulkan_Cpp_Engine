/**
 * @file game.h
 * @brief Game class for the Template Engine game.
 *
 * @ingroup game
 *
 * @details This file contains the declaration of the Game class in the Template Engine game. The Game class provides the main game loop and handles the update and physics update functions.
 * The Game class is responsible for initializing and shutting down the game, as well as running the main game loop. It provides virtual functions for the update and physics update, which can be overridden by derived classes to implement game-specific logic.
 *
 * @example
 * The following example shows how to create a game instance and run the game:
 *
 * @code{.cpp}
 * // Create a game instance
 * std::unique_ptr<Template::Game> game(Template::CreateGame());
 *
 * // Run the game
 * game->Run();
 * @endcode
 *
 * @note The Game class is an abstract base class and cannot be instantiated directly. It can be used to create a game instance by calling the `CreateGame()` function.
 * This class is the parent class of the `TemplateGame` class, which is the main game class for the Template Engine game.
 *
 * @see Template::Game
 * @see Template::CreateGame()
 * @sa main()
 */

#pragma once

#include <string>
#include <chrono>
#include <array>
#include <numeric>
#include <memory>

namespace Template
{
    /**
     * @brief Game class for the Template Engine game.
     *
     * @ingroup game
     *
     * @details The Game class provides the main game loop and handles the update and physics update functions.
     * It is responsible for initializing and shutting down the game, as well as running the main game loop.
     *
     * @note The Game class is an abstract base class and cannot be instantiated directly. It can be used to create a game instance by calling the `CreateGame()` function.
     *
     * @see Template::CreateGame()
     * @sa main()
     * @sa TemplateGame
     * @sa TemplateGame::CreateGame()
     */
    class Game
    {
    public:
        Game();
        explicit Game(const std::string& windowTitle);

        virtual ~Game();

        void Run();

    private:
        void initializeServices();
        void shutdownServices();

        std::string _title; ///< The title of the game window.

        std::chrono::time_point<std::chrono::high_resolution_clock> _lastUpdate { std::chrono::high_resolution_clock::now() }; ///< The time point of the last update.
    };

    extern Game* CreateGame();
} // namespace Template