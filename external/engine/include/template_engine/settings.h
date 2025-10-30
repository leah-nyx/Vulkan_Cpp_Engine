/**
 * @file settings.h
 * @brief Defines the Settings class for managing game settings in the Template Engine game.
 *
 * @ingroup settings
 *
 * @details This file contains the declaration of the Settings class, which is responsible for managing game settings in the Template Engine game.
 * It provides static methods for loading and saving settings, as well as getting and setting individual settings.
 * The Settings class uses the Singleton pattern to ensure that only one instance of the settings is created.
 *
 * @example
 * The following example shows how to use the Settings class to load, get, set, and save settings:
 *
 * @code{.cpp}
 * // Load settings from a file
 * Settings::LoadSettings("settings.json");
 *
 * // Get a setting value
 * SettingResult<std::string> result = Settings::Get<std::string>("binariesFolder");
 * if (result.success)
 * {
 *     std::string binariesFolder = result.value;
 *     // Use the setting value
 * }
 *
 * // Set a setting value
 * Settings::Set<std::string>("binariesFolder", "newBinariesFolder");
 *
 * // Save settings to a file
 * Settings::SaveSettings("settings.json");
 * @endcode
 *
 * @note Do not get a setting value without checking the success status of the SettingResult object.
 * If the value is not found and used anyways, this can lead to undefined behavior.
 *
 * @see Template::Settings
 */

#pragma once

#include <string>
#include <rapidjson/document.h>
#include <vector>
#include <any>
#include <type_traits>
#include <template_engine/logging/logger.h>

namespace Template
{
    /**
     * @brief Represents a single setting with a name and value.
     * @ingroup settings
     */
    struct Setting
    {
        std::string name; ///< The name of the setting.
        std::any value;   ///< The value of the setting.
    };

    /**
     * @brief Represents the result of getting a setting value.
     * @ingroup settings
     *
     * @tparam T The type of the setting value.
     */
    template<typename T>
    struct SettingResult
    {
        bool success;   ///< Indicates whether the setting was found and has the correct type.
        T value {};     ///< The value of the setting if it was found and has the correct type.
    };

    /**
     * @brief The Settings class for managing game settings in the Template Engine game
     * @ingroup settings
     *
     * @details The Settings class is responsible for managing game settings in the Template Engine game.
     * It provides static methods for loading and saving settings, as well as getting and setting individual settings.
     * The Settings class uses the Singleton pattern to ensure that only one instance of the settings is created.
     */
    class Settings
    {
    public:
        static void LoadSettings(const std::string& settingsFilePath);
        static void SaveSettings(const std::string& settingsFilePath);

        /**
         * @brief Gets the value of a setting.
         * @ingroup settings
         *
         * @tparam T The type of the setting value.
         * @param settingName The name of the setting.
         * @return A SettingResult object containing the success status and the value of the setting if it was found and has the correct type.
         */
        template<typename T>
        static inline SettingResult<T> Get(const std::string& settingName)
        {
            for (const auto& setting : _settings)
            {
                if (setting.name == settingName && setting.value.type() == typeid(T))
                {
                    SettingResult<T> result;
                    result.success = true;
                    result.value = std::any_cast<T>(setting.value);
                    return result;
                }
            }

            SettingResult<T> result;
            result.success = false;
            return result;
        }

        /**
         * @brief Sets the value of a setting.
         * @ingroup settings
         *
         * @details If the setting already exists, its value is updated. Otherwise, a new setting is added.
         *
         * @tparam T The type of the setting value.
         * @param settingName The name of the setting.
         * @param value The new value of the setting.
         */
        template<typename T>
        static inline void Set(const std::string& settingName, T value)
        {
            for (auto& setting : _settings)
            {
                if (setting.name == settingName && setting.value.type() == typeid(T))
                {
                    setting.value = value;
                    return;
                }
            }

            Setting setting;
            setting.name = settingName;
            setting.value = value;
            _settings.push_back(setting);
        }

    private:
        /**
         * @brief The settings.
         * @ingroup settings
         *
         * @details Includes the default settings and any settings loaded from a file.
         *
         * @note The default settings are as follows:
         * - "binariesFolder":      "bin"
         * - "gamedataFolder":      "gamedata"
         * - "librariesFolder":     "lib"
         * - "assetsFolder":        "assets"
         * - "configsFolder":       "configs"
         * - "shadersFolder":       "shaders"
         * - "audioFolder":         "audio"
         * - "modelsFolder":        "models"
         * - "texturesFolder":      "textures"
         * - "keybindsFolder":      "keybinds"
         * - "logsFolder":          "logs"
         */
        static inline std::vector<Setting> _settings
        {
            Setting { "binariesFolder", std::string("bin") },
            Setting { "gamedataFolder", std::string("gamedata") },
            Setting { "librariesFolder", std::string("lib") },

            Setting { "assetsFolder", std::string("assets") },
            Setting { "configsFolder", std::string("configs") },
            Setting { "shadersFolder", std::string("shaders") },

            Setting { "audioFolder", std::string("audio") },
            Setting { "fontsFolder", std::string("fonts") },
            Setting { "modelsFolder", std::string("models") },
            Setting { "texturesFolder", std::string("textures") },

            Setting { "keybindsFolder", std::string("keybinds") },
            Setting { "logsFolder", std::string("logs") },
        };

        /**
         * @brief Loads a setting from a JSON document.
         * @ingroup settings
         *
         * @details If the setting is not found or has an invalid type, the program is aborted.
         *
         * @tparam T The type of the setting value.
         * @param settingName The name of the setting.
         * @param document The JSON document to load the setting from.
         * @return The value of the setting.
         */
        template<typename T>
        static inline T loadSetting(const std::string& settingName, const rapidjson::Document& document)
        {
            if (!document.HasMember(settingName.c_str()) || !document[settingName.c_str()].Is<T>())
            {
                SPDLOG_ERROR("Invalid type for setting: {}", settingName);
                throw std::runtime_error("Invalid type for setting: " + settingName);
            }

            return document[settingName.c_str()].Get<T>();
        }

        /**
         * @brief Saves a setting to a JSON document.
         * @ingroup settings
         *
         * @details If the setting already exists, its value is updated. Otherwise, a new setting is added.
         *
         * @tparam T The type of the setting value.
         * @param settingName The name of the setting.
         * @param value The value of the setting.
         * @param document The JSON document to save the setting to.
         */
        template<typename T>
        static inline void saveSetting(const std::string& settingName, T value, rapidjson::Document& document)
        {
            if (document.HasMember(settingName.c_str()))
            {
                document[settingName.c_str()].Set<T>(value);
            }
            else
            {
                rapidjson::Value name;
                name.SetString(settingName.c_str(), settingName.length(), document.GetAllocator());

                rapidjson::Value val;
                val.Set<T>(value);

                document.AddMember(name, val, document.GetAllocator());
            }
        }
    };
} // namespace Template