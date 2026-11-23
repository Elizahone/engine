#include "linux_input.hpp"
#include "Hazel/core/application.hpp"
#include "Hazel/core/input.hpp"
#include <GLFW/glfw3.h>

namespace hazel {

Input* Input::s_instance = new LinuxInput();

bool LinuxInput::isKeyPressedImpl(int keycode) {
    GLFWwindow* window = static_cast<GLFWwindow*> ( Application::getInstance().getWindow().getNativeWindow() );
    auto state = glfwGetKey(window, keycode);
    return state == GLFW_PRESS || state == GLFW_REPEAT;
}

bool LinuxInput::isMouseButtonPressedImpl(int button) {
    GLFWwindow* window = static_cast<GLFWwindow*> ( Application::getInstance().getWindow().getNativeWindow() );
    auto state = glfwGetMouseButton(window, button);
    return state == GLFW_PRESS;
}

std::pair<float, float> LinuxInput::getMousePosImpl() {
    GLFWwindow* window = static_cast<GLFWwindow*> ( Application::getInstance().getWindow().getNativeWindow() );
    double xpos, ypos;
    glfwGetCursorPos(window, &xpos, &ypos);
    return { static_cast<float>(xpos),  static_cast<float>(ypos) };
}



}
