#include "Hazel/core/logger.hpp"
#include "Hazel/core/core.hpp"

#include <spdlog/sinks/stdout_color_sinks.h>

namespace hazel {

    Ref<spdlog::logger> Logger::s_coreLogger;
    Ref<spdlog::logger> Logger::s_clientLogger;

    Ref<spdlog::logger>& Logger::getCoreLogger() {
        return s_coreLogger;
    }

    Ref<spdlog::logger>& Logger::getClientLogger() {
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
