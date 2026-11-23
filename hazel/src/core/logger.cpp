#include "Hazel/core/logger.hpp"

#include <spdlog/sinks/stdout_color_sinks.h>

namespace hazel {

    std::shared_ptr<spdlog::logger> Logger::s_coreLogger;
    std::shared_ptr<spdlog::logger> Logger::s_clientLogger;

    std::shared_ptr<spdlog::logger>& Logger::getCoreLogger() {
        return s_coreLogger;
    }

    std::shared_ptr<spdlog::logger>& Logger::getClientLogger() {
        return s_clientLogger;
    }

    void Logger::init() {
        spdlog::set_pattern("%^[T] %n: %v%$");

        s_coreLogger = spdlog::stdout_color_mt("HAZEL");
        s_coreLogger->set_level(spdlog::level::trace);

        s_clientLogger = spdlog::stdout_color_mt("APP");
        s_clientLogger->set_level(spdlog::level::trace);
    }

}
