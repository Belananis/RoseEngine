// ============================================================================
// editor/main.cpp — Точка входа редактора сцен
// ============================================================================

#include "editor/Editor.h"
#include "core/Log.h"
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

using namespace Engine;

// ============================================================================
// Инициализация ImGui
// ============================================================================

static void SetupImGui(GLFWwindow* window)
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");
}

static void ShutdownImGui()
{
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

// ============================================================================
// Main
// ============================================================================

int main(int argc, char** argv)
{
    CORE_INFO("========================================");
    CORE_INFO("  Rose Editor");
    CORE_INFO("========================================");

    // Инициализация GLFW
    if (glfwInit() != GLFW_TRUE)
    {
        CORE_ERROR("glfwInit() failed!");
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(
        1920, 1080,
        "Rose Editor",
        nullptr, nullptr
    );

    if (!window)
    {
        CORE_ERROR("Не удалось создать окно редактора!");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    // GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        CORE_ERROR("GLAD не инициализирован!");
        return -1;
    }

    // ImGui
    SetupImGui(window);

    // Создание редактора
    Editor editor;
    editor.Initialize(window);

    // Основной цикл редактора
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // ImGui
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        editor.Render();

        ImGui::Render();
        glViewport(0, 0, 1920, 1080);
        glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    editor.Shutdown();
    ShutdownImGui();
    glfwTerminate();

    CORE_INFO("Редактор завершён");
    return 0;
}
