#include <log/Logger.hpp>
#include <spdlog/common.h>
#include <spdlog/logger.h>

#include <memory>
#ifdef __ANDROID__
#    include <spdlog/sinks/android_sink.h>
#else
#    include <spdlog/sinks/stdout_color_sinks.h>
#endif
#include <spdlog/spdlog.h>

namespace Engine::Logger {
    namespace {
        /**
         * @brief Converts log enum to spdlog level
         *
         * @param level Input level
         * @return Spdlog level
         */
        spdlog::level::level_enum toSpdlog(Level level) {
            switch (level) {
                case Level::Trace:
                    return spdlog::level::trace;
                case Level::Debug:
                    return spdlog::level::debug;
                case Level::Info:
                    return spdlog::level::info;
                case Level::Warn:
                    return spdlog::level::warn;
                case Level::Error:
                    return spdlog::level::err;
                case Level::Critical:
                    return spdlog::level::critical;
            }
        }

        /**
         * @brief Creates logger singleton
         *
         * @return Logger instance
         */
        std::shared_ptr<spdlog::logger>& logger() {
            static std::shared_ptr<spdlog::logger> instance = [] {
#ifdef __ANDROID__
                auto sink = std::make_shared<spdlog::sinks::android_sink_mt>();
#else
                auto sink = std::make_shared<spdlog::sinks::stderr_color_sink_mt>();
#endif
                auto log = std::make_shared<spdlog::logger>("engine", sink);

                log->set_pattern("[%H:%M:%S.%e] [%^%l%$] %v");
                log->set_level(spdlog::level::info);

                return log;
            }();

            return instance;
        }
    } // namespace

    /**
     * @brief Initializes logger
     *
     * @param config Logger config
     */
    void init(const Config& config) {
        logger()->set_level(toSpdlog(config.minLevel));
    }

    /**
     * @brief Logs text
     *
     * @param level Severity level of message
     * @param message Message
     */
    void write(Level level, std::string_view message) {
        logger()->log(toSpdlog(level), spdlog::string_view_t{message.data(), message.size()});
    }

    /**
     * @brief Flushes text output
     */
    void shutdown() {
        logger()->flush();
    }
} // namespace Engine::Logger
