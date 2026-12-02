file(GLOB_RECURSE SRCS src/*.cpp)

include(cmake/spdlog.cmake)
include(cmake/glfw.cmake)
include(cmake/imgui.cmake)
include(cmake/glm.cmake)

# ---------GLAD--------------
# target_precompile_headers 是按 target
#     生效的，不分语言。CMake 会为 target
#     里出现的每种源语言各生成一份 PCH
add_library(glad OBJECT ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glad/src/glad.c)
target_include_directories(glad PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glad/include)

set_target_properties(glad PROPERTIES POSITION_INDEPENDENT_CODE ON)


set_target_properties(spdlog PROPERTIES
    POSITION_INDEPENDENT_CODE ON)

add_library(Hazel SHARED ${SRCS})

target_compile_features(Hazel PUBLIC cxx_std_17)
target_compile_definitions(Hazel PRIVATE
    HZ_BUILD_SHARED GLFW_INCLUDE_NONE)

target_include_directories(Hazel
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/glad/include
)
find_package(OpenGL REQUIRED)

target_link_libraries(Hazel
    PUBLIC
    spdlog::spdlog
    glm::glm
    PRIVATE
    glfw
    OpenGL::GL
    glad
    imgui
)

target_precompile_headers(Hazel PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/hzpch.hpp)

if(UNIX AND NOT APPLE)
    set_target_properties(Hazel PROPERTIES
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINE_HIDDEN ON
    )
endif()
