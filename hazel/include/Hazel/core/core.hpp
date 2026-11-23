#ifndef HAZEL_INCLUDE_HAZEL_CORE_CORE_HPP
#define HAZEL_INCLUDE_HAZEL_CORE_CORE_HPP

#ifdef _WIN32
    #ifdef HZ_BUILD_SHARED
        #define HZ_API __declspec(dllexport)
    #else
        #define HZ_API __declspec(dllimport)
    #endif
#else
    #define HZ_API __attribute__((visibility("default")))
#endif


#endif
