#include "Hazel/layer/imgui_layer.hpp"
#include "Hazel/core/application.hpp"
#include "imgui.h"
#include <GLFW/glfw3.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>


namespace hazel {

ImGuiLayer::ImGuiLayer() : Layer("ImGui Layer"){}
ImGuiLayer::~ImGuiLayer() {}

void ImGuiLayer::onAttach() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;   // 开启 docking
    // Setup Dear ImGui style
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();

    // ImGui 1.92+ 默认字体是延迟加载的，选位图还是矢量字体取决于加载时的
    // DisplayFramebufferScale。Wayland/HiDPI 下这个值可能在头两帧后变化，
    // 触发 "font selection heuristic parameters changed" 断言，所以显式指定。
    io.Fonts->AddFontDefaultVector();

    auto* window = static_cast<GLFWwindow*> (
        Application::getInstance().getWindow().getNativeWindow()
    );
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(nullptr);
}

void ImGuiLayer::onDetach() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void ImGuiLayer::begin() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

void ImGuiLayer::end() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    ImGuiIO& io = ImGui::GetIO();
    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        GLFWwindow* backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}

void  ImGuiLayer::onImGuiRender() {
    // 每帧提交一次 dockspace（铺满主 viewport），其他窗口才能停靠进去
    // PassthruCentralNode：host 窗口不画背景、中央空白区透明且输入穿透，
    // 底下的 OpenGL 渲染就能透出来
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(),
                                 ImGuiDockNodeFlags_PassthruCentralNode);

    static bool show_demo_window = true;
    if (show_demo_window)
        ImGui::ShowDemoWindow(&show_demo_window);
}

}
