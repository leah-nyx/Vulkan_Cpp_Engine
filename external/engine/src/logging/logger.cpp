/**
 * @file logger.cpp
 * @brief Represents a logger that manages logging settings and provides functions for initializing, rotating, and shutting down the logger.
 *
 * @ingroup logging
 *
 * @details This class represents a logger that manages logging settings and provides functions for initializing, rotating, and shutting down the logger.
 * The class includes a constructor and a destructor for initializing and shutting down the logger.
 * It also includes functions for initializing the logger with default settings, rotating logs based on the maximum number of log files, and shutting down the logger.
 * The class uses the SPDLOG library for logging and supports features such as thread pooling, file rotation, log file size limits, and log pattern customization.
 *
 * @example
 * The following example shows how to use the Logger class:
 *
 * @code{.cpp}
 * // Create an instance of the Logger class
 * Logger logger;
 *
 * // Log a message with trace level
 * SPDLOG_TRACE("This is a trace message");
 *
 * // Log a message with info level
 * SPDLOG_INFO("This is an info message");
 *
 * // Log a message with error level
 * SPDLOG_ERROR("This is an error message");
 * @endcode
 *
 * @see logger.h
 * @see Template::Logger
 */

#include <template_engine/logging/logger.h>
#include <template_engine/settings.h>
#include <template_engine/platform/filesystem.h>
#include <filesystem>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace Template
{
    /**
     * @brief Constructs a Logger object.
     * @ingroup logging
     */
    Logger::Logger()
    {
        init();
    }

    /**
     * @brief Destructs a Logger object.
     * @ingroup logging
     */
    Logger::~Logger()
    {
        shutdown();
    }

    /**
     * @brief Initializes the logger with default settings.
     * @ingroup logging
     *
     * @details This function initializes the logger with default settings.
     * It retrieves the required settings from the configuration file and sets default values if the settings are not found.
     * The function initializes the thread pool, creates a log file path based on the current date and time, and creates a rotating file sink for logging.
     * It also creates an optional console sink for logging in debug mode.
     * Finally, the function registers and sets the default logger, sets the log pattern, and flushes logs on the debug level.
     *
     * @note This function is called by the constructor.
     *
     * @see Template::Logger::Logger()
     */
    void Logger::init()
    {
        if (!Settings::Get<std::string>("logsFolder").success)
        {
            SPDLOG_ERROR("Failed to get logs folder setting, using default");
            Settings::Set("logsFolder", "logs");
        }

        if (!Settings::Get<std::string>("logsFileBaseName").success)
        {
            SPDLOG_ERROR("Failed to get logs file base name setting, using default");
            Settings::Set("logsFileBaseName", "log_");
        }

        if (!Settings::Get<std::string>("logsFileFormat").success)
        {
            SPDLOG_ERROR("Failed to get logs file format setting, using default");
            Settings::Set("logsFileFormat", "%Y-%m-%d_%H-%M-%S");
        }

        if (!Settings::Get<std::string>("logsFileExtension").success)
        {
            SPDLOG_ERROR("Failed to get logs file extension setting, using default");
            Settings::Set("logsFileExtension", ".txt");
        }

        if (!Settings::Get<std::string>("loggerName").success)
        {
            SPDLOG_ERROR("Failed to get logger name setting, using default");
            Settings::Set("loggerName", "logger");
        }

        if (!Settings::Get<std::string>("loggerPattern").success)
        {
            SPDLOG_ERROR("Failed to get logger pattern setting, using default");
            Settings::Set("loggerPattern", "[%Y-%m-%d %H:%M:%S.%e] [%l] [%t] %v");
        }

        if (!Settings::Get<int>("maxLogFiles").success)
        {
            SPDLOG_ERROR("Failed to get max log files setting, using default");
            Settings::Set("maxLogFiles", 10);
        }

        if (!Settings::Get<int>("maxLogFileSize").success)
        {
            SPDLOG_ERROR("Failed to get max log file size setting, using default");
            Settings::Set("maxLogFileSize", 1024 * 1024 * 5);
        }

        spdlog::init_thread_pool(8192, 1);

        auto now = std::chrono::system_clock::now();
        auto now_c = std::chrono::system_clock::to_time_t(now);
        std::stringstream ss;
        ss << std::put_time(std::localtime(&now_c), Settings::Get<std::string>("logsFileFormat").value.c_str());

        auto filePath = FileSystem::GetLogsPath() / (Settings::Get<std::string>("logsFileBaseName").value + ss.str() + Settings::Get<std::string>("logsFileExtension").value);

        auto rotating_sink = std::make_shared<spdlog::sinks::rotating_file_sink_mt>(filePath.string(), Settings::Get<int>("maxLogFileSize").value, Settings::Get<int>("maxLogFiles").value);
        rotating_sink->set_level(spdlog::level::debug);
        SPDLOG_TRACE("Rotating file sink initialized, address {}, path: {}", reinterpret_cast<void*>(rotating_sink.get()), filePath.string());

        std::vector<spdlog::sink_ptr> sinks { rotating_sink };
        #ifdef DEBUG
            auto console_sink = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
            SPDLOG_TRACE("Console sink initialized, address {}", reinterpret_cast<void*>(console_sink.get()));
            console_sink->set_level(spdlog::level::warn);
            sinks.push_back(console_sink);
        #endif

        auto logger = std::make_shared<spdlog::async_logger>(Settings::Get<std::string>("loggerName").value, sinks.begin(), sinks.end(), spdlog::thread_pool(), spdlog::async_overflow_policy::block);
        SPDLOG_TRACE("Logger initialized, address {}", reinterpret_cast<void*>(logger.get()));

        spdlog::register_logger(logger);
        spdlog::set_default_logger(logger);
        spdlog::set_pattern(Settings::Get<std::string>("loggerPattern").value);
        spdlog::flush_on(spdlog::level::debug);

        SPDLOG_INFO("Logger initalized");

        rotateLogs();
    }

    /**
     * @brief Rotates logs based on the maximum number of log files.
     * @ingroup logging
     *
     * @details This function rotates logs based on the maximum number of log files.
     * It checks the number of log files in the logs directory and removes the oldest log file if the maximum number of log files is reached.
     * The function finds the oldest log file by comparing the last write time of each log file.
     * If the oldest log file cannot be found, an error message is logged.
     *
     * @note This function is called by the init() function.
     *
     * @see Template::Logger::init()
     * @sa Template::Logger::Logger()
     */
    void Logger::rotateLogs()
    {
        SPDLOG_DEBUG("Rotating logs");

        while (std::distance(std::filesystem::directory_iterator(FileSystem::GetLogsPath()), std::filesystem::directory_iterator{}) > Settings::Get<int>("maxLogFiles").value)
        {
            SPDLOG_DEBUG("Max log files {} reached, removing oldest log file", Settings::Get<int>("maxLogFiles").value);

            std::filesystem::path oldestFile;
            std::filesystem::file_time_type oldestTime = std::filesystem::file_time_type::max();

            for (const auto& file : std::filesystem::directory_iterator(FileSystem::GetLogsPath()))
            {
                if (file.is_regular_file())
                {
                    std::filesystem::file_time_type fileTime = std::filesystem::last_write_time(file);
                    if (fileTime < oldestTime)
                    {
                        oldestTime = fileTime;
                        oldestFile = file.path();
                    }
                }
            }

            if (oldestFile.empty())
            {
                SPDLOG_ERROR("Failed to find oldest log file");
                return;
            }

            SPDLOG_TRACE("Removing oldest log file: {}", oldestFile.string());
            std::filesystem::remove(oldestFile);
        }
    }

    /**
     * @brief Shuts down the logger.
     * @ingroup logging
     *
     * @details This function shuts down the logger.
     * It drops and shuts down the logger using the logger name specified in the configuration file.
     *
     * @note This function is called by the destructor.
     *
     * @see Template::Logger::~Logger()
     */
    void Logger::shutdown()
    {
        SPDLOG_INFO("Shutting down logger");
        spdlog::drop(Settings::Get<std::string>("loggerName").value);
        spdlog::shutdown();
    }
} // namespace Template
