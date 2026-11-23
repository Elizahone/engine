if (NOT TARGET imgui)

    set(IMGUI_PATH "${CMAKE_CURRENT_SOURCE_DIR}/thirdparty/imgui")
    file(GLOB IMGUI_SRC "${IMGUI_PATH}/*.cpp")
    file(GLOB IMGUI_HEADER "${IMGUI_PATH}/*.h")
    set(IMGUI_BACKEND_SRC
        "${IMGUI_PATH}/backends/imgui_impl_glfw.cpp"
        "${IMGUI_PATH}/backends/imgui_impl_opengl3.cpp"
    )
    set(IMGUI_BACKEND_HEADER
        "${IMGUI_PATH}/backends/imgui_impl_glfw.h"
        "${IMGUI_PATH}/backends/imgui_impl_opengl3.h"
    )

    add_library(imgui OBJECT ${IMGUI_SRC} ${IMGUI_BACKEND_SRC})
    target_include_directories(imgui PUBLIC
        "${IMGUI_PATH}"
        "${IMGUI_PATH}/backends"
    )

endif()
