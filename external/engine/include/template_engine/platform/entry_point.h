/**
 * @file entry_point.h
 * @brief Entry point for the Template Engine game.
 *
 * @ingroup entry_point
 *
 * @details This file contains the entry point for the Template Engine game. It defines the `main()` function, which serves as the starting point of the game.
 * The `main()` function performs the following steps:
 * 1. Loads the game settings from the "settings.json" file.
 * 2. Conditionally disables the console window in the release build.
 * 3. Creates an instance of the game using the `CreateGame()` function.
 * 4. Runs the game by calling the `Run()` method on the game instance.
 * 5. Deletes the game instance after the game has finished running.
 *
 * @example
 * The following example shows how to use the `main()` function to run the game:
 *
 * @code{.cpp}
 * int main(int argc, char** argv)
 * {
 *     // Load settings
 *     auto settingsPath = Template::FileSystem::GetConfigsPath() / "settings.json";
 *     Template::Settings::LoadSettings(settingsPath.string());
 *
 *     // Disable console
 *     #ifdef RELEASE
 *         FreeConsole();
 *     #endif
 *
 *     // Create game
 *     auto* game = Template::CreateGame();
 *
 *     // Run game
 *     SPDLOG_INFO("Running game");
 *     game->Run();
 *
 *     // Delete game
 *     SPDLOG_INFO("Deleting game");
 *     delete game;
 *
 *     return 0;
 * }
 * @endcode
 *
 * @see Template::CreateGame()
 * @see Template::Game
 * @see main.cpp
 * @see main()
 * @sa main.cpp
 * @sa Template::Settings
 */

#pragma once

#include <template_engine/service_locator.h>
#include <template_engine/logging/logger.h>
#include <template_engine/settings.h>
#include <template_engine/platform/filesystem.h>

// Keep headers
#include <template_engine/core/game.h>

#ifdef DEBUG
    #define SPDLOG_TRACE_ON
    #define SPDLOG_DEBUG_ON
#endif

/**
 * @brief The main entry point for the Template Engine game.
 * @ingroup entry_point
 *
 * @details The `main()` function is the entry point for the Template Engine game. It performs the necessary initialization steps, such as loading settings and creating the game instance, and then runs the game loop.
 * The function takes two parameters: `argc` and `argv`, which represent the number of command-line arguments and an array of command-line arguments, respectively.
 * The function returns the exit status of the program.
 *
 * @param argc The number of command-line arguments.
 * @param argv An array of command-line arguments.
 * @return The exit status of the program.
 *
 * @note This implementation is not platform-specific and can be used on any platform.
 * This is due to the use of SDL and Vulkan instead of platform-specific APIs.
 *
 * @note As a game engine, the arguments passed to the `main()` function are not used.
 */
int main(int argc, char** argv)
{
    // Load settings
    auto settingsPath = Template::FileSystem::GetConfigsPath() / "settings.json";
    Template::Settings::LoadSettings(settingsPath.string());

    // Disable console
    #ifdef RELEASE
        FreeConsole();
    #endif

    // Create game
    auto* game = Template::CreateGame();

    // Run game
    SPDLOG_INFO("Running game");
    game->Run();

    // Delete game
    SPDLOG_INFO("Deleting game");
    delete game;

    return 0;
}