#pragma once

#include <format>
#include <string_view>
#include <utility>

namespace Engine::Logger {
    enum class Level {
        Trace,
        Debug,
        Info,
        Warn,
        Error,
        Critical,
    };

    struct Config {
        Level minLevel = Level::Info;
    };

    void init(const Config& config);

    void write(Level level, std::string_view message);

    void shutdown();

    template <class... Args>
    void trace(std::format_string<Args...> fmt, Args&&... args) {
        write(Level::Trace, std::format(fmt, std::forward<Args>(args)...));
    }

    template <class... Args>
    void debug(std::format_string<Args...> fmt, Args&&... args) {
        write(Level::Debug, std::format(fmt, std::forward<Args>(args)...));
    }

    template <class... Args>
    void info(std::format_string<Args...> fmt, Args&&... args) {
        write(Level::Info, std::format(fmt, std::forward<Args>(args)...));
    }

    template <class... Args>
    void warn(std::format_string<Args...> fmt, Args&&... args) {
        write(Level::Warn, std::format(fmt, std::forward<Args>(args)...));
    }

    template <class... Args>
    void error(std::format_string<Args...> fmt, Args&&... args) {
        write(Level::Error, std::format(fmt, std::forward<Args>(args)...));
    }

    template <class... Args>
    void critical(std::format_string<Args...> fmt, Args&&... args) {
        write(Level::Critical, std::format(fmt, std::forward<Args>(args)...));
    }
} // namespace Engine::Logger
