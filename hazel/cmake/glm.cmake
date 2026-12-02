find_package(glm QUIET)

if (NOT glm_FOUND)

include(FetchContent)
option(GLM_ENABLE_CXX_17 "Enable C++ 17" ON)
option(GLM_BUILD_LIBRARY "Build dynamic/static library" OFF)

FetchContent_Declare(
    glm
    GIT_REPOSITORY https://github.com/g-truc/glm.git
    GIT_TAG        1.0.3
    GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(glm)

endif()

