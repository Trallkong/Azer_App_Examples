//
// Created by Trallkong on 2026/5/31.
//

#include "editor_layer.h"
#include "base/SceneSerializer.h"
#include "commands/CreateObjectCommand.h"
#include "commands/DeleteObjectCommand.h"
#include "commands/TextureCommand.h"

EditorLayer::EditorLayer()
{
}

void EditorLayer::OnAttach(EngineContext& ctx)
{
    Layer::OnAttach(ctx);
    m_Renderer = &ctx.renderer;

    // assets 根目录
    m_AssetsRoot = FileSystem::ResolvePath("./assets");

    // 默认路径
    std::string defaultScene = FileSystem::Join(m_AssetsRoot, "scenes/scene.json");
    strncpy_s(m_SavePath, defaultScene.c_str(), sizeof(m_SavePath) - 1);
    strncpy_s(m_LoadPath, defaultScene.c_str(), sizeof(m_LoadPath) - 1);

    // 加载自定义字体
    ImGuiIO& io = ImGui::GetIO();
    const std::string fontPath = FileSystem::Join(m_AssetsRoot, "fonts/HarmonyOS_Sans_Regular.ttf");
    io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 16.0f, nullptr, io.Fonts->GetGlyphRangesChineseFull());
    io.Fonts->Build();

    // 初始化面板，注入 CommandHistory
    m_ScenePanel.Init(ctx.renderer);
    m_HierarchyPanel.SetScene(&m_Scene);
    m_HierarchyPanel.SetHistory(&m_History);
    m_InspectorPanel.SetHistory(&m_History);
    m_AssetBrowser.Init(ctx.renderer, m_AssetsRoot);

    // 默认纹理
    m_DefaultTexture = Texture::Create(ctx.renderer, FileSystem::Join(m_AssetsRoot, "azer_logo.png"));

    // 创建一些测试对象
    auto& obj1 = m_Scene.CreateObject("Player");
    obj1.SetSize(128.0f, 128.0f);
    obj1.SetColor(glm::vec4(0.2f, 0.6f, 1.0f, 1.0f));
    obj1.GetTransform().Position = glm::vec3(-200.0f, 0.0f, 0.0f);

    auto& obj2 = m_Scene.CreateObject("Enemy");
    obj2.SetSize(96.0f, 96.0f);
    obj2.SetColor(glm::vec4(1.0f, 0.2f, 0.2f, 1.0f));
    obj2.GetTransform().Position = glm::vec3(200.0f, 100.0f, 0.0f);

    auto& obj3 = m_Scene.CreateObject("Background");
    obj3.SetSize(512.0f, 512.0f);
    obj3.SetColor(glm::vec4(0.3f, 0.3f, 0.3f, 1.0f));
    obj3.GetTransform().Position = glm::vec3(0.0f, 0.0f, 0.0f);
    obj3.SetTexture(m_DefaultTexture);
    obj3.SetTexturePath(m_AssetsRoot + "/textures/wallpaper.png");

    // 清空历史（测试对象不算入 undo）
    m_History.Clear();
}

void EditorLayer::OnDetach()
{
    Layer::OnDetach();
}

void EditorLayer::OnUpdate(float delta)
{
    Layer::OnUpdate(delta);
    m_ScenePanel.OnUpdate(delta);

    auto* selected = m_HierarchyPanel.GetSelectedObject();

    // ===== Gizmo 更新（优先于点击选中）=====
    bool gizmoConsumed = false;
    if (selected && m_ScenePanel.IsHovered())
    {
        ImVec2 localMouse = {
            ImGui::GetIO().MousePos.x - m_ScenePanel.GetPanelPos().x,
            ImGui::GetIO().MousePos.y - m_ScenePanel.GetPanelPos().y
        };
        glm::vec2 worldMouse = m_ScenePanel.ScreenToWorld(localMouse);
        gizmoConsumed = m_MoveGizmo.Update(
            m_ScenePanel.GetCamera(), worldMouse, selected, &m_History);
    }

    // 处理 Scene 面板的点击选中（gizmo 消费输入时跳过）
    if (m_ScenePanel.HasClickRequest())
    {
        if (gizmoConsumed)
        {
            m_ScenePanel.ConsumeClick();
        }
        else
        {
            glm::vec2 worldPos = m_ScenePanel.GetClickWorldPos();
            m_ScenePanel.ConsumeClick();

            const auto& objects = m_Scene.GetObjects();
            GameObject* hit = nullptr;
            for (auto it = objects.rbegin(); it != objects.rend(); ++it)
            {
                const auto& obj = *it;
                if (!obj->IsVisible()) continue;

                const auto& t = obj->GetTransform();
                const auto& size = obj->GetSize();

                float halfW = size.x * t.Scale.x / 2.0f;
                float halfH = size.y * t.Scale.y / 2.0f;
                auto box = AABB2D::FromCenter(
                    glm::vec2(t.Position.x, t.Position.y),
                    glm::vec2(halfW, halfH));

                if (Collision::PointInAABB(worldPos, box))
                {
                    hit = obj.get();
                    break;
                }
            }

            if (hit)
                m_HierarchyPanel.SetSelectedID(hit->GetID());
            else
                m_HierarchyPanel.ClearSelection();
        }
    }

    // AssetBrowser 纹理应用到选中对象
    if (m_AssetBrowser.HasNewSelection())
    {
        auto tex = m_AssetBrowser.GetSelectedTexture();
        const auto& texPath = m_AssetBrowser.GetSelectedFilePath();
        m_AssetBrowser.ConsumeSelection();
        auto* selObj = m_HierarchyPanel.GetSelectedObject();
        if (selObj && tex)
        {
            auto oldTex = selObj->GetTexture();
            const auto& oldPath = selObj->GetTexturePath();
            m_History.Execute(CreateScope<TextureCommand>(
                selObj, oldTex, tex, oldPath, texPath));
        }
    }

    // 快捷键
    HandleKeyboardShortcuts();
}

void EditorLayer::OnPhysicsUpdate(float fixedDelta)
{
    Layer::OnPhysicsUpdate(fixedDelta);
}

void EditorLayer::OnInterpolate(float alpha)
{
    Layer::OnInterpolate(alpha);
}

void EditorLayer::OnDraw()
{
    m_ScenePanel.BeginScene();

    // 绘制场景中的所有对象
    for (const auto& obj : m_Scene.GetObjects())
    {
        if (!obj->IsVisible())
            continue;

        const auto& t = obj->GetTransform();
        const auto& size = obj->GetSize();
        const auto& color = obj->GetColor();

        float x = t.Position.x - size.x * t.Scale.x / 2.0f;
        float y = t.Position.y - size.y * t.Scale.y / 2.0f;
        float w = size.x * t.Scale.x;
        float h = size.y * t.Scale.y;

        auto tex = obj->GetTexture();
        if (tex)
        {
            SDL_FRect src = {0, 0, static_cast<float>(tex->GetWidth()), static_cast<float>(tex->GetHeight())};
            SDL_FRect dst = {x, y, w, h};
            m_Renderer->DrawTexture(tex.get(), src, dst, t.Rotation.z, color.a);
        }
        else
        {
            m_Renderer->DrawColorQuad(x, y, w, h, color);
        }
    }

    // 选中高亮
    auto* selected = m_HierarchyPanel.GetSelectedObject();
    if (selected && selected->IsVisible())
    {
        const auto& t = selected->GetTransform();
        const auto& size = selected->GetSize();
        float x = t.Position.x - size.x * t.Scale.x / 2.0f;
        float y = t.Position.y - size.y * t.Scale.y / 2.0f;
        float w = size.x * t.Scale.x;
        float h = size.y * t.Scale.y;

        float thickness = 2.0f / m_ScenePanel.GetCamera().GetZoom();
        glm::vec4 selColor(1.0f, 0.9f, 0.0f, 1.0f);
        m_Renderer->DrawColorQuad(x - thickness, y - thickness, w + thickness * 2, thickness, selColor);
        m_Renderer->DrawColorQuad(x - thickness, y + h, w + thickness * 2, thickness, selColor);
        m_Renderer->DrawColorQuad(x - thickness, y, thickness, h, selColor);
        m_Renderer->DrawColorQuad(x + w, y, thickness, h, selColor);
    }

    // ===== Move Gizmo =====
    if (selected)
        m_MoveGizmo.Draw(*m_Renderer, m_ScenePanel.GetCamera(), selected);

    m_ScenePanel.EndScene();
}

void EditorLayer::OnEvent(Event& event)
{
    Layer::OnEvent(event);
    m_ScenePanel.OnEvent(event);
}

void EditorLayer::OnImGuiRender()
{
    Layer::OnImGuiRender();

    // 菜单栏
    DrawMenuBar();

    // 全屏 DockSpace
    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport(), ImGuiDockNodeFlags_PassthruCentralNode);

    // 各面板
    m_ScenePanel.OnImGuiRender();
    m_HierarchyPanel.OnImGuiRender();

    // Inspector 跟随选中
    m_InspectorPanel.SetTarget(m_HierarchyPanel.GetSelectedObject());
    m_InspectorPanel.OnImGuiRender();

    m_AssetBrowser.OnImGuiRender();
    m_ConsolePanel.OnImGuiRender();

    // History 面板
    ImGui::Begin("History", nullptr, ImGuiWindowFlags_AlwaysAutoResize);
    ImGui::Text("Undo: %zu | Redo: %zu", m_History.GetUndoCount(), m_History.GetRedoCount());
    if (m_History.CanUndo())
        ImGui::TextDisabled("  Next undo: %s", m_History.GetUndoDescription().c_str());
    if (m_History.CanRedo())
        ImGui::TextDisabled("  Next redo: %s", m_History.GetRedoDescription().c_str());
    ImGui::End();

    // Save/Load 弹窗
    DrawSavePopup();
    DrawLoadPopup();
}

// ============================================================
//  菜单栏
// ============================================================

void EditorLayer::DrawMenuBar()
{
    if (ImGui::BeginMainMenuBar())
    {
        if (ImGui::BeginMenu("File"))
        {
            if (ImGui::MenuItem("Save Scene", "Ctrl+S"))
                m_ShowSavePopup = true;
            if (ImGui::MenuItem("Load Scene", "Ctrl+O"))
                m_ShowLoadPopup = true;
            ImGui::EndMenu();
        }
        ImGui::EndMainMenuBar();
    }
}

void EditorLayer::DrawSavePopup()
{
    if (m_ShowSavePopup)
    {
        ImGui::OpenPopup("Save Scene");
        m_ShowSavePopup = false;
    }

    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(500, 0), ImGuiCond_Appearing);

    if (ImGui::BeginPopupModal("Save Scene", nullptr,
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoDocking))
    {
        ImGui::Text("Save scene to JSON file:");
        ImGui::Separator();

        ImGui::InputText("Path", m_SavePath, sizeof(m_SavePath));

        ImGui::Separator();

        if (ImGui::Button("Save", ImVec2(120, 0)))
        {
            SaveScene(m_SavePath);
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0)))
            ImGui::CloseCurrentPopup();

        ImGui::EndPopup();
    }
}

void EditorLayer::DrawLoadPopup()
{
    if (m_ShowLoadPopup)
    {
        ImGui::OpenPopup("Load Scene");
        m_ShowLoadPopup = false;
    }

    ImVec2 center = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(center, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(500, 0), ImGuiCond_Appearing);

    if (ImGui::BeginPopupModal("Load Scene", nullptr,
        ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoDocking))
    {
        ImGui::Text("Load scene from JSON file:");
        ImGui::Separator();

        ImGui::InputText("Path", m_LoadPath, sizeof(m_LoadPath));

        ImGui::Separator();

        if (ImGui::Button("Load", ImVec2(120, 0)))
        {
            LoadScene(m_LoadPath);
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0)))
            ImGui::CloseCurrentPopup();

        ImGui::EndPopup();
    }
}

// ============================================================
//  Save / Load
// ============================================================

void EditorLayer::SaveScene(const std::string& filepath)
{
    if (SceneSerializer::Save(m_Scene, filepath, m_AssetsRoot))
        AZ_INFO("Scene saved: {}", filepath);
    else
        AZ_ERROR("Failed to save scene: {}", filepath);
}

void EditorLayer::LoadScene(const std::string& filepath)
{
    if (!std::filesystem::exists(filepath))
    {
        AZ_ERROR("Scene file not found: {}", filepath);
        return;
    }

    if (SceneSerializer::Load(m_Scene, filepath, m_AssetsRoot, *m_Renderer))
    {
        m_History.Clear();
        m_HierarchyPanel.ClearSelection();
        AZ_INFO("Scene loaded: {}", filepath);
    }
    else
    {
        AZ_ERROR("Failed to load scene: {}", filepath);
    }
}

// ============================================================
//  快捷键
// ============================================================

void EditorLayer::HandleKeyboardShortcuts()
{
    ImGuiIO& io = ImGui::GetIO();
    bool ctrl = io.KeyCtrl;
    bool shift = io.KeyShift;

    // Ctrl+Z → Undo
    if (ctrl && !shift && ImGui::IsKeyPressed(ImGuiKey_Z))
    {
        if (m_History.CanUndo())
            m_History.Undo();
    }

    // Ctrl+Y 或 Ctrl+Shift+Z → Redo
    if ((ctrl && ImGui::IsKeyPressed(ImGuiKey_Y)) ||
        (ctrl && shift && ImGui::IsKeyPressed(ImGuiKey_Z)))
    {
        if (m_History.CanRedo())
            m_History.Redo();
    }

    // Ctrl+S → Save
    if (ctrl && !shift && ImGui::IsKeyPressed(ImGuiKey_S))
        m_ShowSavePopup = true;

    // Ctrl+O → Load
    if (ctrl && !shift && ImGui::IsKeyPressed(ImGuiKey_O))
        m_ShowLoadPopup = true;
}
