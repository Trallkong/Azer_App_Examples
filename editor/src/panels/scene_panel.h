//
// Created by Aier on 2026/5/31.
//

#pragma once

#include <Azer.h>

using namespace azer;

class ScenePanel
{
public:
    ScenePanel() = default;

    void Init(Renderer& renderer);
    void OnUpdate(float delta);
    void OnEvent(Event& event);
    void OnImGuiRender();

    // 场景渲染：BeginScene → 画内容 → EndScene
    void BeginScene();
    void EndScene();

    bool IsHovered() const { return m_Hovered; }
    bool IsFocused() const { return m_Focused; }
    Camera2D& GetCamera() { return m_Camera; }
    const Camera2D& GetCamera() const { return m_Camera; }

    // 面板屏幕坐标（左上角）
    ImVec2 GetPanelPos() const { return m_PanelPos; }

    // 屏幕坐标（面板局部）→ 世界坐标
    glm::vec2 ScreenToWorld(const ImVec2& screenPos) const;

    // 点击选中：左键点击时为 true，读完后消费掉
    bool HasClickRequest() const { return m_ClickRequest; }
    glm::vec2 GetClickWorldPos() const { return m_ClickWorldPos; }
    void ConsumeClick() { m_ClickRequest = false; }

private:
    void DrawGrid();
    void HandleInput();

    Renderer* m_Renderer = nullptr;
    Ref<Framebuffer> m_Framebuffer;
    Camera2D m_Camera;

    // 输入状态
    bool m_Hovered = false;
    bool m_Focused = false;
    bool m_MiddleDragging = false;
    float m_PendingScroll = 0.0f;
    ImVec2 m_PanelPos = {0, 0};

    // 点击选中
    bool m_ClickRequest = false;
    glm::vec2 m_ClickWorldPos{0.0f};

    // 网格配置
    float m_GridSpacing = 32.0f;
    glm::vec4 m_GridColor = glm::vec4(0.3f, 0.3f, 0.3f, 0.5f);
    glm::vec4 m_GridAxisColor = glm::vec4(0.5f, 0.5f, 0.5f, 0.8f);
};
