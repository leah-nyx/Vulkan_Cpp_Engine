/**
 * @file logger.h
 * @brief Defines the Logger class for logging messages in the Template Engine game.
 *
 * @ingroup logging
 *
 * @details This file contains the declaration of the Logger class, which is responsible for logging messages in the Template Engine game.
 * It includes the necessary headers from the spdlog library for logging functionality.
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
 * @endcode
 *
 * @see Template::Logger
 * @see logger.cpp
 */

#pragma once

#ifdef DEBUG
    #define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_TRACE  ///< Defines the active log level as trace for debug builds.
#else
    #define SPDLOG_ACTIVE_LEVEL SPDLOG_LEVEL_INFO   ///< Defines the active log level as info for release builds.
#endif

#include <spdlog/spdlog.h>
#include <spdlog/sinks/rotating_file_sink.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <spdlog/async.h>
#include <thread>
#include <string>

namespace Template
{
    /**
     * @brief The Logger class for logging messages in the Template Engine game.
     *
     * @ingroup logging
     *
     * @details The Logger class provides functionality for logging messages in the Template Engine game.
     * It initializes the logger, sets the log level based on the DEBUG macro, and provides methods for logging messages with different log levels.
     */
    class Logger
    {
    public:
        Logger();
        ~Logger();

    private:
        void init();
        void shutdown();

        void rotateLogs();

        std::shared_ptr<spdlog::async_logger> _logger; ///< The logger instance.
    };
} // namespace Template