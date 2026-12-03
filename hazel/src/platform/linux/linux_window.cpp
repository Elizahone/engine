#include "hzpch.hpp"
#include "linux_window.hpp"
#include <GLFW/glfw3.h>
#include <cstdlib>
#include "Hazel/core/logger.hpp"
#include "Hazel/events/application_event.hpp"
#include "Hazel/events/key_event.hpp"
#include "Hazel/events/mouse_event.hpp"
#include <glad/glad.h>

namespace hazel {
    static bool s_GLFWInitialized = false;

    static void GLFWErrorCallback(int error, const char* description) {
        HZ_CORE_ERROR("GLFW ERROR ({0}): {1}", error, description);
    }

    UXWindow::UXWindow(const WindowProp& props) {
        init(props);
    }
    UXWindow::~UXWindow() {
        destroy();
    }

    void UXWindow::onUpdate() {
        glfwPollEvents();
        glfwSwapBuffers(m_window);
    }

    unsigned int UXWindow::getWidth() const {
        return this->m_window_data.width;
    }

    unsigned int UXWindow::getHeight() const {
        return this->m_window_data.height;
    }

    void* UXWindow::getNativeWindow() const {
        return this->m_window;
    }

    void UXWindow::setVSync(bool enabled) {
        if (enabled) glfwSwapInterval(1);
        else glfwSwapInterval(0);

        this->m_window_data.VSync = enabled;
    }

    void UXWindow::setEventCallback(const EventCallbackFn& callback) {
        this->m_window_data.callback = callback;
    }
    bool UXWindow::isVSync() const {
        return this->m_window_data.VSync;
    }

    void UXWindow::init(const WindowProp& props) {
        if (!s_GLFWInitialized) {
            if ( !glfwInit() ) {
                HZ_CORE_ERROR("Error: GLFW initilization failed");
                exit(EXIT_FAILURE);
                return ;
            }
            s_GLFWInitialized = true;
        }
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        m_window_data.width = props.width;
        m_window_data.height = props.height;
        m_window_data.title = props.title;
        this->m_window = glfwCreateWindow(m_window_data.width, m_window_data.height, m_window_data.title.c_str(), NULL, NULL);
        if (m_window == nullptr) {
            HZ_CORE_ERROR("Could not create window: {0} {1} {2}", m_window_data.title, m_window_data.width, m_window_data.height);
            exit(EXIT_FAILURE);
        }

        HZ_CORE_INFO("Create window successfully: {0} {1} {2}", m_window_data.title, m_window_data.width, m_window_data.height);

        glfwMakeContextCurrent(m_window);

        if ( !gladLoadGLLoader( (GLADloadproc)(glfwGetProcAddress) ) ) {
            HZ_CORE_ERROR("Failed to initialize GLAD");
            exit(EXIT_FAILURE);
        }

        glfwSetWindowUserPointer(m_window, &m_window_data);
        setVSync(true);

        // set GLFW callbacks
        glfwSetWindowSizeCallback(m_window, [](GLFWwindow* window, int width, int height) -> void {
            WindowData* data_ptr = static_cast<WindowData*>( glfwGetWindowUserPointer(window) );
            data_ptr->width = width;
            data_ptr->height = height;
            WindowResizeEvent event(width, height);
            data_ptr->callback(event);
        });

        glfwSetWindowCloseCallback(m_window, [](GLFWwindow* window)->void {
            WindowData* data_ptr = static_cast<WindowData*>( glfwGetWindowUserPointer(window) );
            WindowCloseEvent event;
            data_ptr->callback(event);
        });

        // glfwSetFramebufferSizeCallback(m_window, [](GLFWwindow* window, int width, int height)->void{
        //     glViewport(0, 0, width, height);
        // });

        glfwSetKeyCallback(m_window, [](GLFWwindow* window, int key, int scancode, int action, int mods)->void {
            WindowData* data_ptr = static_cast<WindowData*>( glfwGetWindowUserPointer(window) );
            switch (action) {
                case GLFW_PRESS: {
                    KeyPressedEvent event(key, 0);
                    data_ptr->callback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    KeyReleasedEvent event(key);
                    data_ptr->callback(event);
                    break;
                }
                case GLFW_REPEAT: {
                    KeyPressedEvent event(key, 1);
                    data_ptr->callback(event);
                    break;
                }
            }
        });

        glfwSetMouseButtonCallback(m_window, [](GLFWwindow* window, int button, int action, int mods)->void {
            WindowData* data_ptr = static_cast<WindowData*>( glfwGetWindowUserPointer(window) );
            switch (action) {
                case GLFW_PRESS: {
                    MouseButtonPressed event(button);
                    data_ptr->callback(event);
                    break;
                }
                case GLFW_RELEASE: {
                    MouseButtonReleased event(button);
                    data_ptr->callback(event);
                    break;
                }
            }
        });

        glfwSetScrollCallback(m_window, [](GLFWwindow* window, double xoffset, double yoffset)->void {
            WindowData* data_ptr = static_cast<WindowData*>( glfwGetWindowUserPointer(window) );
            MouseScrolledEvent event(xoffset, yoffset);
            data_ptr->callback(event);
        });

        glfwSetCursorPosCallback(m_window, [](GLFWwindow *window, double x_pos, double y_pos)->void {
            WindowData* data_ptr = static_cast<WindowData*>( glfwGetWindowUserPointer(window) );
            MouseMovedEvent event(static_cast<float>(x_pos), static_cast<float>(y_pos));
            data_ptr->callback(event);
        });

        glfwSetErrorCallback(GLFWErrorCallback);
    }


    unsigned int UXWindow::getFramebufferWidth() const {
        int width;
        glfwGetFramebufferSize(m_window, &width, nullptr);
        return width;
    }
    unsigned int UXWindow::getFramebufferHeight() const {
        int height;
        glfwGetFramebufferSize(m_window, nullptr, &height);
        return height;
    }

    void UXWindow::destroy() {
        if (m_window) {
            glfwDestroyWindow(m_window);
            m_window = nullptr;
        }
    }

    Window* Window::Create(const WindowProp& props) {
        return new UXWindow(props);
    }

}
