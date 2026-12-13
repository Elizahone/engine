#pragma once
#include <memory>

#ifdef _WIN32
    #ifdef HZ_BUILD_SHARED
        #define HZ_API __declspec(dllexport)
    #else
        #define HZ_API __declspec(dllimport)
    #endif
#else
    #define HZ_API __attribute__((visibility("default")))
#endif


namespace hazel {

    template<typename T>
    using Ref = std::shared_ptr<T>;

    template<typename T>
    using Scope = std::unique_ptr<T>;

}
