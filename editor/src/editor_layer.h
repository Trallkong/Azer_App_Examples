//
// Created by Trallkong on 2026/5/31.
//

#pragma once
#include <Azer.h>
#include "commands/CommandHistory.h"
#include "gizmo/MoveGizmo.h"
#include "panels/scene_panel.h"
#include "panels/console_panel.h"
#include "panels/scene_hierarchy_panel.h"
#include "panels/inspector_panel.h"
#include "panels/asset_browser_panel.h"

using namespace azer;

class EditorLayer : public Layer
{
public:
    EditorLayer();
    ~EditorLayer() override = default;

    void OnAttach(EngineContext& ctx) override;
    void OnDetach() override;
    void OnUpdate(float delta) override;
    void OnPhysicsUpdate(float fixedDelta) override;
    void OnInterpolate(float alpha) override;
    void OnDraw() override;
    void OnEvent(Event& event) override;
    void OnImGuiRender() override;

private:
    void HandleKeyboardShortcuts();
    void DrawMenuBar();
    void DrawSavePopup();
    void DrawLoadPopup();
    void SaveScene(const std::string& filepath);
    void LoadScene(const std::string& filepath);

    Renderer* m_Renderer = nullptr;
    std::string m_AssetsRoot;  // assets/ 绝对路径

    CommandHistory m_History;
    Scene m_Scene;
    ScenePanel m_ScenePanel;
    ConsolePanel m_ConsolePanel;
    SceneHierarchyPanel m_HierarchyPanel;
    InspectorPanel m_InspectorPanel;
    AssetBrowserPanel m_AssetBrowser;
    MoveGizmo m_MoveGizmo;

    Ref<Texture> m_DefaultTexture;

    // Save/Load 弹窗状态
    bool m_ShowSavePopup = false;
    bool m_ShowLoadPopup = false;
    char m_SavePath[256] = "";
    char m_LoadPath[256] = "";
};
