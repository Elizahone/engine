#ifndef HAZEL_INCLUDE_HAZEL_CORE_LOGGER_HPP
#define HAZEL_INCLUDE_HAZEL_CORE_LOGGER_HPP

#include "core.hpp"
#include <memory>
#include <spdlog/spdlog.h>
#include <cstdlib>


namespace hazel {

class HZ_API Logger {
public:
    static void init();

    // 底层 spdlog logger 的不透明句柄。
    static std::shared_ptr<spdlog::logger>& getCoreLogger();
    static std::shared_ptr<spdlog::logger>& getClientLogger();

private:
    static std::shared_ptr<spdlog::logger> s_coreLogger;
    static std::shared_ptr<spdlog::logger> s_clientLogger;
};

}


#define HZ_CORE_TRACE(...)  ::hazel::Logger::getCoreLogger()->trace(__VA_ARGS__)
#define HZ_CORE_INFO(...)   ::hazel::Logger::getCoreLogger()->info(__VA_ARGS__)
#define HZ_CORE_WARN(...)   ::hazel::Logger::getCoreLogger()->warn(__VA_ARGS__)
#define HZ_CORE_ERROR(...)  ::hazel::Logger::getCoreLogger()->error(__VA_ARGS__)
#define HZ_CORE_FATAL(...)  ::hazel::Logger::getCoreLogger()->critical(__VA_ARGS__)

#define HZ_CLIENT_TRACE(...) ::hazel::Logger::getClientLogger()->trace(__VA_ARGS__)
#define HZ_CLIENT_INFO(...)  ::hazel::Logger::getClientLogger()->info(__VA_ARGS__)
#define HZ_CLIENT_WARN(...)  ::hazel::Logger::getClientLogger()->warn(__VA_ARGS__)
#define HZ_CLIENT_ERROR(...) ::hazel::Logger::getClientLogger()->error(__VA_ARGS__)
#define HZ_CLIENT_FATAL(...) ::hazel::Logger::getClientLogger()->critical(__VA_ARGS__)


#ifndef NDEBUG
    #define HZ_ASSERT(check, ...) do { \
        if (!(check)) { \
            HZ_CLIENT_ERROR("Assertion Failed: " __VA_ARGS__); \
            std::abort(); \
        } \
    } while (false)

    #define HZ_CORE_ASSERT(check, ...) do { \
        if (!(check)) { \
            HZ_CORE_ERROR("Assertion Failed: " __VA_ARGS__); \
            std::abort(); \
        } \
    } while (false)
#else
    #define HZ_ASSERT(check, ...) ((void)0)
    #define HZ_CORE_ASSERT(check, ...) ((void)0)
#endif


#endif
