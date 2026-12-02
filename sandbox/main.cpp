#include <Hazel/Hazel.hpp>
#include <Hazel/core/entry_point.hpp>
#include <Hazel/layer/imgui_layer.hpp>




class SandBox : public hazel::Application {
public:
    SandBox() {
    }
    ~SandBox() {}
};

extern hazel::Application* hazel::CreateApplication() {
    return new SandBox();
}
