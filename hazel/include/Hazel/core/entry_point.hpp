#include "application.hpp"
#include "logger.hpp"

int main(int argc, char** argv) {
    hazel::Logger::init();
    HZ_CORE_INFO("Application running...");
    hazel::Application* app = hazel::CreateApplication();
    app->run();
    delete app;
}
