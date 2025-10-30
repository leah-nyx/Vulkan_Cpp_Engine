/**
 * @file main.cpp
 * @brief File containing the declaration of the TemplateGame class and the `CreateGame()` function.
 *
 * @details This file contains the creation point of the Template Engine game object. It defines the `CreateGame()` function, which is responsible for creating a new instance of the `TemplateGame` class.
 * The `TemplateGame` class is a derived class of the `Template::Game` base class. It overrides the constructor to set the game title and provides an implementation for the `CreateGame()` function.
 * The `CreateGame()` function retrieves the window name from the settings and creates a new instance of the `TemplateGame` class with the retrieved window name. If the window name is not specified in the settings, it uses the default name "Template Engine".
 *
 * @example
 * The following example shows how to use the `CreateGame()` function to create a new instance of the `TemplateGame` class:
 *
 * @code{.cpp}
 * int main()
 * {
 *     Template::Game* game = Template::CreateGame();
 *     game->Run();
 *     delete game;
 *     return 0;
 * }
 * @endcode
 *
 * @note Despite the fact that this file is named "main.cpp", it is not the main entry point for the game. The main entry point is defined in the `entry_point.h` file.
 *
 * @see Template::Game
 * @see Template::CreateGame()
 * @see TemplateGame
 * @see TemplateGame::CreateGame()
 * @sa main()
 */

#include <template_engine/platform/entry_point.h>
#include <template_engine/core/game.h>

/**
 * @brief The TemplateGame class for managing the Template Engine game.
 *
 * @details The TemplateGame class is responsible for managing the Template Engine game.
 * It is a derived class of the `Template::Game` base class and overrides the constructor to set the game title.
 * It also provides an implementation for the `CreateGame()` function, which creates a new instance of the `TemplateGame` class.
 *
 * @note The TemplateGame class is derived from the `Template::Game` base class.
 *
 * @see Template::Game
 * @see Template::CreateGame()
 */
class TemplateGame : public Template::Game
{
public:
    /**
     * @brief Constructs a new instance of the TemplateGame class.
     * @param title The title of the game.
     *
     * @see TemplateGame
     * @see TemplateGame::CreateGame()
     * @sa Template::Game
     * @sa Template::CreateGame()
     */
    explicit TemplateGame(std::string title) : Game(std::move(title)) {}
};

/**
 * @brief Creates a new instance of the TemplateGame class.
 *
 * @details If the window name is not specified in the settings, the function will use the default name "Template Engine".
 * If an error occurs while retrieving the window name from the settings, an error message will be logged and the default name will be used.
 *
 * @return A pointer to the newly created TemplateGame object.
 */
Template::Game* Template::CreateGame()
{
    if (!Template::Settings::Get<std::string>("windowName").success)
    {
        SPDLOG_ERROR("Failed to get window name from settings, using default");
        Template::Settings::Set<std::string>("windowName", "Template Engine");
    }
    return new TemplateGame(Template::Settings::Get<std::string>("windowName").value);
}