// ============================================================================
// Editor.cpp — Реализация редактора
// ============================================================================

#include "Editor.h"
#include "core/Log.h"
#include <imgui.h>

namespace Engine {

    Editor::Editor()
    {
        CORE_INFO("Создание редактора");
    }

    Editor::~Editor()
    {
        CORE_INFO("Уничтожение редактора");
    }

    void Editor::Initialize(GLFWwindow* window)
    {
        m_Window = window;
        m_Initialized = true;

        CORE_INFO("Редактор инициализирован");
    }

    void Editor::Shutdown()
    {
        m_Initialized = false;
        CORE_INFO("Редактор завершён");
    }

    void Editor::Render()
    {
        if (!m_Initialized)
            return;

        // Верхняя панель
        RenderToolbar();

        // Левая панель — иерархия сцены
        ImGui::Begin("Scene Hierarchy");
        RenderSceneHierarchy();
        ImGui::End();

        // Правая панель — инспектор
        ImGui::Begin("Inspector");
        RenderInspector();
        ImGui::End();

        // Центр — viewport сцены
        ImGui::Begin("Viewport");
        RenderViewport();
        ImGui::End();

        // Нижняя панель — консоль
        ImGui::Begin("Console");
        RenderConsole();
        ImGui::End();

        // Правая нижняя — браузер ассетов
        ImGui::Begin("Asset Browser");
        RenderAssetBrowser();
        ImGui::End();
    }

    void Editor::RenderToolbar()
    {
        if (ImGui::BeginMainMenuBar())
        {
            // File
            if (ImGui::BeginMenu("File"))
            {
                if (ImGui::MenuItem("New Scene"))
                    CORE_INFO("Создание новой сцены");

                if (ImGui::MenuItem("Open Scene"))
                    CORE_INFO("Открытие сцены");

                if (ImGui::MenuItem("Save Scene"))
                    CORE_INFO("Сохранение сцены");

                ImGui::Separator();
                if (ImGui::MenuItem("Exit"))
                    glfwSetWindowShouldClose(m_Window, true);

                ImGui::EndMenu();
            }

            // Edit
            if (ImGui::BeginMenu("Edit"))
            {
                if (ImGui::MenuItem("Settings"))
                    CORE_INFO("Открытие настроек");

                ImGui::EndMenu();
            }

            // Window
            if (ImGui::BeginMenu("Window"))
            {
                if (ImGui::MenuItem("Profiler"))
                    CORE_INFO("Открытие профайлера");

                ImGui::EndMenu();
            }

            // Play controls
            ImGui::Separator();
            if (ImGui::Button("Play"))
            {
                m_Playing = true;
                m_Paused = false;
                CORE_INFO("Play mode started");
            }

            if (m_Playing)
            {
                if (ImGui::Button(m_Paused ? "Resume" : "Pause"))
                {
                    m_Paused = !m_Paused;
                    CORE_INFO(m_Paused ? "Paused" : "Resumed");
                }

                if (ImGui::Button("Stop"))
                {
                    m_Playing = false;
                    m_Paused = false;
                    CORE_INFO("Stopped");
                }
            }

            ImGui::EndMainMenuBar();
        }
    }

    void Editor::RenderSceneHierarchy()
    {
        // TODO: отрисовка дерева сущностей
        ImGui::Text("Scene Hierarchy");
        ImGui::Separator();

        // Пример: отрисовка тестовой сущности
        ImGui::TreeNode("Player");
        ImGui::Text("  Position: (0, 0, 0)");
        ImGui::TreePop();

        ImGui::TreeNode("Enemy");
        ImGui::Text("  Position: (10, 0, 0)");
        ImGui::TreePop();
    }

    void Editor::RenderInspector()
    {
        ImGui::Text("Inspector");
        ImGui::Separator();

        // Свойства выбранной сущности
        static char nameBuf[256] = "Player";
        ImGui::Text("Name:");
        ImGui::InputText("##name", nameBuf, 256);

        static Vec3 pos(0, 0, 0);
        ImGui::Text("Position:");
        ImGui::DragFloat3("##pos", &pos.x);

        static Vec3 rot(0, 0, 0);
        ImGui::Text("Rotation:");
        ImGui::DragFloat3("##rot", &rot.x);

        static Vec3 scale(1, 1, 1);
        ImGui::Text("Scale:");
        ImGui::DragFloat3("##scale", &scale.x);
    }

    void Editor::RenderAssetBrowser()
    {
        ImGui::Text("Asset Browser");
        ImGui::Separator();
        ImGui::Text("Drag & drop assets here");
    }

    void Editor::RenderConsole()
    {
        ImGui::Text("Console");
        ImGui::Separator();

        // Вывод логов в консоль редактора
        ImGui::TextColored(ImVec4(0, 1, 0, 1), "[INFO] Editor initialized");
        ImGui::TextColored(ImVec4(1, 1, 0, 1), "[WARN] No scene loaded");
        ImGui::TextColored(ImVec4(1, 0, 0, 1), "[ERROR] None");
    }

    void Editor::RenderViewport()
    {
        // TODO: отрисовка viewport сцены
        ImVec2 size = ImGui::GetContentRegionAvail();
        ImGui::Text("Viewport (%.0f x %.0f)", size.x, size.y);

        // Рамка viewport
        ImGui::PushStyleColor(ImGuiCol_Border, ImVec4(0.2f, 0.2f, 0.2f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 1.0f);
        ImGui::InvisibleButton("viewport", size);
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();

        // Координаты мыши в viewport
        ImVec2 mousePos = ImGui::GetMousePos();
        if (ImGui::IsItemHovered())
        {
            ImVec2 rectMin = ImGui::GetItemRectMin();
            Vec2 worldPos = Vec2(
                (mousePos.x - rectMin.x) / size.x,
                (mousePos.y - rectMin.y) / size.y
            );
            ImGui::SetTooltip("World: (%.2f, %.2f)", worldPos.x, worldPos.y);
        }
    }

} // namespace Engine
