find_package(spdlog QUIET)

if (NOT spdlog_FOUND)

include(FetchContent)
FetchContent_Declare(spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG        v1.17.0
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(spdlog)
set_target_properties(spdlog PROPERTIES
    POSITION_INDEPENDENT_CODE ON)

endif()
