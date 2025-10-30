/**
 * @file settings.cpp
 * @brief Contains the implementation of the Settings class for loading and saving settings from/to a JSON file.
 *
 * @ingroup settings
 *
 * @details This file contains the implementation of the Settings class, which provides functionality for loading and saving settings from/to a JSON file.
 * The Settings class uses the RapidJSON library to parse and generate JSON data.
 *
 * @example
 * The following example shows how to use the Settings class:
 *
 * @code{.cpp}
 * // Load settings from a JSON file
 * Settings::LoadSettings("settings.json");
 *
 * // Save settings to a JSON file
 * Settings::SaveSettings("settings.json");
 * @endcode
 *
 * @see Template::Settings
 * @see settings.h
 */

#include <template_engine/settings.h>
#include <template_engine/logging/logger.h>
#include <fstream>
#include <rapidjson/document.h>
#include <rapidjson/istreamwrapper.h>
#include <rapidjson/ostreamwrapper.h>
#include <rapidjson/prettywriter.h>

namespace Template
{
    /**
     * @brief Loads settings from a JSON file.
     * @ingroup settings
     *
     * @details This function loads settings from the specified JSON file.
     * It opens the file, reads its contents into a string, and parses the JSON data using the RapidJSON library.
     * The function then iterates over the JSON object and sets the corresponding settings based on the value types.
     * If any errors occur during file opening, parsing, or setting, the function logs an error message and aborts the program.
     *
     * @param settingsFilePath The path to the JSON settings file.
     *
     * @see Settings::Set()
     * @see Settings::Get()
     * @see Settings::SaveSettings()
     */
    void Settings::LoadSettings(const std::string& settingsFilePath)
    {
        std::ifstream file(settingsFilePath);
        if (!file.is_open())
        {
            SPDLOG_CRITICAL("Failed to open settings file: {}", settingsFilePath);
            return;
        }

        std::string str((std::istreambuf_iterator<char>(file)),
                         std::istreambuf_iterator<char>());
        file.close();

        rapidjson::Document doc;
        doc.Parse(str.c_str());

        if (doc.HasParseError())
        {
            SPDLOG_CRITICAL("Failed to parse settings file: {}", settingsFilePath);
            return;
        }
        
        if (!doc.IsObject())
        {
            SPDLOG_CRITICAL("Settings file is not an object: {}", settingsFilePath);
            return;
        }

        for (rapidjson::Value::ConstMemberIterator itr = doc.MemberBegin(); itr != doc.MemberEnd(); ++itr)
        {
            switch (itr->value.GetType())
            {
                case rapidjson::Type::kStringType:
                    Set<std::string>(itr->name.GetString(), itr->value.GetString());
                    break;
                case rapidjson::Type::kNumberType:
                    if (itr->value.IsInt())
                    {
                        Set<int>(itr->name.GetString(), itr->value.GetInt());
                    }
                    else if (itr->value.IsDouble())
                    {
                        Set<double>(itr->name.GetString(), itr->value.GetDouble());
                    }
                    else
                    {
                        SPDLOG_ERROR("Invalid number type for setting: {}", itr->name.GetString());
                    }
                    break;
                case rapidjson::Type::kTrueType:
                case rapidjson::Type::kFalseType:
                    Set<bool>(itr->name.GetString(), itr->value.GetBool());
                    break;
                default:
                    SPDLOG_ERROR("Invalid type for setting: {}", itr->name.GetString());
                    break;
            }
        }
    }

    /**
     * @brief Saves settings to a JSON file.
     * @ingroup settings
     *
     * @details This function saves the current settings to the specified JSON file.
     * It creates a RapidJSON document, sets it as an object, and iterates over the settings to add them to the document.
     * The function then opens the file, creates a PrettyWriter, and writes the document to the file in a pretty formatted JSON format.
     * If any errors occur during file opening or writing, the function logs an error message.
     *
     * @param settingsFilePath The path to the JSON settings file.
     *
     * @see Settings::Set()
     * @see Settings::Get()
     * @see Settings::LoadSettings()
     */
    void Settings::SaveSettings(const std::string& settingsFilePath)
    {
        rapidjson::Document doc;
        doc.SetObject();

        for (const auto& setting : _settings)
        {
            if (setting.value.type() == typeid(std::string))
            {
                saveSetting<const char*>(setting.name, std::any_cast<std::string>(setting.value).c_str(), doc);
            }
            else if (setting.value.type() == typeid(int))
            {
                saveSetting<int>(setting.name, std::any_cast<int>(setting.value), doc);
            }
            else if (setting.value.type() == typeid(double) || setting.value.type() == typeid(float))
            {
                saveSetting<double>(setting.name, std::any_cast<double>(setting.value), doc);
            }
            else if (setting.value.type() == typeid(bool))
            {
                saveSetting<bool>(setting.name, std::any_cast<bool>(setting.value), doc);
            }
            else
            {
                SPDLOG_ERROR("Invalid type for setting: {}", setting.name);
            }
        }

        std::ofstream file(settingsFilePath);
        if (!file.is_open())
        {
            SPDLOG_CRITICAL("Failed to open settings file: {}", settingsFilePath);
        }

        rapidjson::OStreamWrapper osw(file);
        rapidjson::PrettyWriter<rapidjson::OStreamWrapper> writer(osw);
        doc.Accept(writer);

        file.close();
    }
} // namespace Template