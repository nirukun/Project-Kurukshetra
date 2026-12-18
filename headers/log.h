#pragma once

#include <iostream>
#include <sstream>
#include <string>

namespace kurukshetra
{
    enum class LogLevel
    {
        Info,
        Warn,
        Error
    };

    inline void log_message(LogLevel level, const std::string& message, const char* file = nullptr, int line = 0)
    {
        const char* prefix = "[INFO] ";
        std::ostream* stream = &std::clog;

        switch (level)
        {
        case LogLevel::Info:
            prefix = "[INFO] ";
            stream = &std::clog;
            break;
        case LogLevel::Warn:
            prefix = "[WARN] ";
            stream = &std::cerr;
            break;
        case LogLevel::Error:
            prefix = "[ERROR] ";
            stream = &std::cerr;
            break;
        }

        (*stream) << prefix << message;
        if (file != nullptr)
        {
            (*stream) << " (" << file << ":" << line << ")";
        }
        (*stream) << std::endl;
    }
} // namespace kurukshetra

#define LOG_INFO(msg)                                                        \
    do                                                                       \
    {                                                                        \
        std::ostringstream oss_;                                             \
        oss_ << msg;                                                         \
        kurukshetra::log_message(kurukshetra::LogLevel::Info, oss_.str());   \
    } while (0)

#define LOG_WARN(msg)                                                                          \
    do                                                                                         \
    {                                                                                          \
        std::ostringstream oss_;                                                               \
        oss_ << msg;                                                                           \
        kurukshetra::log_message(kurukshetra::LogLevel::Warn, oss_.str(), __FILE__, __LINE__); \
    } while (0)

#define LOG_ERROR(msg)                                                                          \
    do                                                                                          \
    {                                                                                           \
        std::ostringstream oss_;                                                                \
        oss_ << msg;                                                                            \
        kurukshetra::log_message(kurukshetra::LogLevel::Error, oss_.str(), __FILE__, __LINE__); \
    } while (0)
