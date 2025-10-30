/**
 * @file filesystem.h
 * @brief Filesystem utility functions for the Template Engine game.
 *
 * @ingroup filesystem
 *
 * @details This file contains utility functions for working with the filesystem in the Template Engine game. It provides functions to retrieve various paths within the game's directory structure, such as the root path, binaries path, gamedata path, libraries path, assets path, configs path, shaders path, audio path, models path, keybinds path, and logs path.
 * The `FileSystem` class is a static class that provides inline functions to retrieve the different paths. These functions use the `Settings` class to retrieve the corresponding folder names from the game's settings.
 *
 * @example
 * The following example shows how to use the `FileSystem` class to retrieve the different paths:
 *
 * @code{.cpp}
 * // Get the root path
 * auto rootPath = Template::FileSystem::GetRootPath();
 *
 * // Get the assets path
 * auto assetsPath = Template::FileSystem::GetAssetsPath();
 *
 * // Get the logs path
 * auto logsPath = Template::FileSystem::GetLogsPath();
 * @endcode
 *
 * @note The `FileSystem` class is a static class and cannot be instantiated.
 *
 * @note The functions in the `FileSystem` class return `std::filesystem::path` objects, which are defined in the `<filesystem>` header.
 * These can be converted to `std::string` objects using the `string()` function.
 *
 * @see Template::Path
 * @see Template::FileSystem
 * @sa Template::Settings
 */

#pragma once

#include <filesystem>
#include <string>
#include <template_engine/settings.h>

namespace Template
{
    using Path = std::filesystem::path; ///< Defines Template::Path as an alias for `std::filesystem::path`.

    /**
     * @brief Filesystem utility functions for the Template Engine game.
     *
     * @ingroup filesystem
     *
     * @details The `FileSystem` class provides utility functions to retrieve various paths within the game's directory structure.
     * It uses the `Settings` class to retrieve the corresponding folder names from the game's settings.
     */
    class FileSystem
    {
    public:
        /**
         * @brief Get the root path of the game.
         * @ingroup filesystem
         *
         * @details The root path is the current working directory where the game is executed.
         *
         * @return The root path of the game.
         */
        static inline Path GetRootPath() { return std::filesystem::current_path(); }

        /**
         * @brief Get the binaries path of the game.
         * @ingroup filesystem
         *
         * @details The binaries path is the path where the game's binary files are located.
         * It is obtained by appending the "binariesFolder" setting value to the root path.
         *
         * @return The binaries path of the game.
         *
         * @note The binaries path is the path where dll files and other binary files (other than the main executable) are located.
         * This is not currently used in the Template Engine game.
         *
         * @see Template::FileSystem::GetRootPath()
         */
        static inline Path GetBinariesPath() { return GetRootPath() / Settings::Get<std::string>("binariesFolder").value; }

        /**
         * @brief Get the gamedata path of the game.
         * @ingroup filesystem
         *
         * @details The gamedata path is the path where the game's data files are located.
         * It is obtained by appending the "gamedataFolder" setting value to the root path.
         *
         * @return The gamedata path of the game.
         *
         * @note The gamedata path is the path where the game's data files are located, such as assets, configs, shaders, audio, models, and keybinds.
         *
         * @see Template::FileSystem::GetRootPath()
         */
        static inline Path GetGamedataPath() { return GetRootPath() / Settings::Get<std::string>("gamedataFolder").value; }

        /**
         * @brief Get the libraries path of the game.
         * @ingroup filesystem
         *
         * @details The libraries path is the path where the game's external library files are located.
         * It is obtained by appending the "librariesFolder" setting value to the root path.
         *
         * @return The libraries path of the game.
         *
         * @note The libraries path is the path where the game's external library files are located. This can be used to load external libraries at runtime.
         * This is not currently used in the Template Engine game.
         *
         * @see Template::FileSystem::GetRootPath()
         */
        static inline Path GetLibrariesPath() { return GetRootPath() / Settings::Get<std::string>("librariesFolder").value; }

        /**
         * @brief Get the assets path of the game.
         * @ingroup filesystem
         *
         * @details The assets path is the path where the game's asset files are located.
         * It is obtained by appending the "assetsFolder" setting value to the gamedata path.
         *
         * @return The assets path of the game.
         *
         * @see Template::FileSystem::GetGamedataPath()
         */
        static inline Path GetAssetsPath() { return GetGamedataPath() / Settings::Get<std::string>("assetsFolder").value; }

        /**
         * @brief Get the configs path of the game.
         * @ingroup filesystem
         *
         * @details The configs path is the path where the game's configuration files are located.
         * It is obtained by appending the "configsFolder" setting value to the gamedata path.
         *
         * @return The configs path of the game.
         *
         * @see Template::FileSystem::GetGamedataPath()
         */
        static inline Path GetConfigsPath() { return GetGamedataPath() / Settings::Get<std::string>("configsFolder").value; }

        /**
         * @brief Get the shaders path of the game.
         * @ingroup filesystem
         *
         * @details The shaders path is the path where the game's shader files are located.
         * It is obtained by appending the "shadersFolder" setting value to the gamedata path.
         *
         * @return The shaders path of the game.
         *
         * @see Template::FileSystem::GetGamedataPath()
         */
        static inline Path GetShadersPath() { return GetGamedataPath() / Settings::Get<std::string>("shadersFolder").value; }

        /**
         * @brief Get the audio path of the game.
         * @ingroup filesystem
         *
         * @details The audio path is the path where the game's audio files are located.
         * It is obtained by appending the "audioFolder" setting value to the assets path.
         *
         * @return The audio path of the game.
         *
         * @see Template::FileSystem::GetAssetsPath()
         */
        static inline Path GetAudioPath() { return GetAssetsPath() / Settings::Get<std::string>("audioFolder").value; }

        /**
         * @brief Get the fonts path of the game.
         * @ingroup filesystem
         *
         * @details The fonts path is the path where the game's font files are located.
         * It is obtained by appending the "fontsFolder" setting value to the assets path.
         *
         * @return The fonts path of the game.
         *  
         * @see Template::FileSystem::GetAssetsPath()
         */
        static inline Path GetFontsPath() { return GetAssetsPath() / Settings::Get<std::string>("fontsFolder").value; }

        /**
         * @brief Get the models path of the game.
         * @ingroup filesystem
         *
         * @details The models path is the path where the game's model files are located.
         * It is obtained by appending the "modelsFolder" setting value to the assets path.
         *
         * @return The models path of the game.
         *
         * @see Template::FileSystem::GetAssetsPath()
         */
        static inline Path GetModelsPath() { return GetAssetsPath() / Settings::Get<std::string>("modelsFolder").value; }

        /**
         * @brief Get the textures path of the game.
         * @ingroup filesystem
         *
         * @details The textures path is the path where the game's texture files are located.
         * It is obtained by appending the "texturesFolder" setting value to the assets path.
         *
         * @return The textures path of the game.
         *
         * @see Template::FileSystem::GetAssetsPath()
         */
        static inline Path GetTexturesPath() { return GetAssetsPath() / Settings::Get<std::string>("texturesFolder").value; }

        /**
         * @brief Get the keybinds path of the game.
         * @ingroup filesystem
         *
         * @details The keybinds path is the path where the game's keybind files are located.
         * It is obtained by appending the "keybindsFolder" setting value to the configs path.
         *
         * @return The keybinds path of the game.
         *
         * @see Template::FileSystem::GetConfigsPath()
         */
        static inline Path GetKeybindsPath() { return GetConfigsPath() / Settings::Get<std::string>("keybindsFolder").value; }

        /**
         * @brief Get the logs path of the game.
         * @ingroup filesystem
         *
         * @details The logs path is the path where the game's log files are located.
         * It is obtained by appending the "logsFolder" setting value to the configs path.
         *
         * @return The logs path of the game.
         *
         * @see Template::FileSystem::GetConfigsPath()
         */
        static inline Path GetLogsPath() { return GetConfigsPath() / Settings::Get<std::string>("logsFolder").value; }
    };
} // namespace Template