//
// Created by Aier on 2026/5/31.
//

#include "scene_panel.h"

void ScenePanel::Init(Renderer& renderer)
{
    m_Renderer = &renderer;

    FramebufferSpec spec;
    spec.width = 1280;
    spec.height = 720;
    spec.hasDepth = true;
    m_Framebuffer = Framebuffer::Create(renderer, spec);
}

void ScenePanel::OnUpdate(float delta)
{
    HandleInput();
}

void ScenePanel::OnEvent(Event& event)
{
    EventDispatcher dispatcher(event);

    // 滚轮
    dispatcher.Dispatch<MouseScrolledEvent>([this](const MouseScrolledEvent& e)
    {
        if (m_Hovered)
            m_PendingScroll += e.GetOffsetY();
        return false;
    });

    // 左键点击选中（在 OnEvent 里捕获，因为 ImGui 会消费鼠标）
    dispatcher.Dispatch<MouseButtonPressedEvent>([this](const MouseButtonPressedEvent& e)
    {
        if (m_Hovered && e.GetButton() == SDL_BUTTON_LEFT)
        {
            ImVec2 mousePos = ImGui::GetIO().MousePos;
            float localX = mousePos.x - m_PanelPos.x;
            float localY = mousePos.y - m_PanelPos.y;

            if (localX >= 0 && localY >= 0 &&
                localX < static_cast<float>(m_Framebuffer->GetWidth()) &&
                localY < static_cast<float>(m_Framebuffer->GetHeight()))
            {
                m_ClickWorldPos = ScreenToWorld(ImVec2(localX, localY));
                m_ClickRequest = true;
            }
        }
        return false;
    });
}

void ScenePanel::BeginScene()
{
    m_Renderer->SetRenderTarget(m_Framebuffer.get());

    uint32_t fbW = m_Framebuffer->GetWidth();
    uint32_t fbH = m_Framebuffer->GetHeight();

    m_Renderer->SetCamera(m_Camera);

    // 清除背景
    float zoom = m_Camera.GetZoom();
    float camX = m_Camera.GetTransform().Position.x;
    float camY = m_Camera.GetTransform().Position.y;
    float halfW = fbW / (2.0f * zoom);
    float halfH = fbH / (2.0f * zoom);
    m_Renderer->DrawColorQuad(camX - halfW, camY - halfH, halfW * 2, halfH * 2,
        glm::vec4(0.15f, 0.15f, 0.15f, 1.0f));

    DrawGrid();
}

void ScenePanel::EndScene()
{
    m_Renderer->SetRenderTarget(nullptr);
    m_Renderer->ResetRenderState();
}

void ScenePanel::OnImGuiRender()
{
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0, 0));
    ImGui::Begin("Scene", nullptr, ImGuiWindowFlags_NoScrollWithMouse);

    m_Hovered = ImGui::IsWindowHovered();
    m_Focused = ImGui::IsWindowFocused();
    m_PanelPos = ImGui::GetCursorScreenPos();

    ImVec2 avail = ImGui::GetContentRegionAvail();
    if (avail.x > 0 && avail.y > 0)
    {
        uint32_t fbW = m_Framebuffer->GetWidth();
        uint32_t fbH = m_Framebuffer->GetHeight();
        if (static_cast<uint32_t>(avail.x) != fbW || static_cast<uint32_t>(avail.y) != fbH)
            m_Framebuffer->Resize(static_cast<uint32_t>(avail.x), static_cast<uint32_t>(avail.y));

        ImGui::Image(m_Framebuffer->GetColorTextureHandle(), avail);
    }

    ImGui::End();
    ImGui::PopStyleVar();
}

void ScenePanel::HandleInput()
{
    if (!m_Hovered) return;

    ImGuiIO& io = ImGui::GetIO();

    // 中键拖拽：平移
    if (ImGui::IsMouseClicked(ImGuiMouseButton_Middle))
        m_MiddleDragging = true;
    if (!ImGui::IsMouseDown(ImGuiMouseButton_Middle))
        m_MiddleDragging = false;

    if (m_MiddleDragging)
    {
        ImVec2 delta = io.MouseDelta;
        float zoom = m_Camera.GetZoom();
        auto pos = m_Camera.GetTransform().Position;
        pos.x -= delta.x / zoom;
        pos.y -= delta.y / zoom;
        auto t = m_Camera.GetTransform();
        t.Position = pos;
        m_Camera.SetTransform(t);
    }

    // 滚轮：围绕鼠标缩放
    if (m_PendingScroll != 0.0f)
    {
        float scroll = m_PendingScroll;
        m_PendingScroll = 0.0f;

        float zoomFactor = 1.0f + scroll * 0.1f;
        float oldZoom = m_Camera.GetZoom();
        float newZoom = glm::clamp(oldZoom * zoomFactor, 0.1f, 10.0f);

        // 鼠标在面板内的局部坐标
        ImVec2 mousePos = io.MousePos;
        float localX = mousePos.x - m_PanelPos.x;
        float localY = mousePos.y - m_PanelPos.y;

        // 鼠标对应的屏幕中心坐标（NDC 范围 -1~1）
        uint32_t fbW = m_Framebuffer->GetWidth();
        uint32_t fbH = m_Framebuffer->GetHeight();
        float ndcX = (localX / fbW - 0.5f) * 2.0f;  // -1 ~ 1
        float ndcY = (localY / fbH - 0.5f) * 2.0f;

        // 鼠标在世界坐标中的位置（缩放前后应该不变）
        auto pos = m_Camera.GetTransform().Position;
        float worldMouseX = pos.x + ndcX * fbW / (2.0f * oldZoom);
        float worldMouseY = pos.y + ndcY * fbH / (2.0f * oldZoom);

        // 调整相机位置，使鼠标下的世界点保持不动
        pos.x = worldMouseX - ndcX * fbW / (2.0f * newZoom);
        pos.y = worldMouseY - ndcY * fbH / (2.0f * newZoom);

        auto t = m_Camera.GetTransform();
        t.Position = pos;
        m_Camera.SetTransform(t);
        m_Camera.SetZoom(newZoom);
    }
}

glm::vec2 ScenePanel::ScreenToWorld(const ImVec2& localScreenPos) const
{
    uint32_t fbW = m_Framebuffer->GetWidth();
    uint32_t fbH = m_Framebuffer->GetHeight();
    float zoom = m_Camera.GetZoom();
    float camX = m_Camera.GetTransform().Position.x;
    float camY = m_Camera.GetTransform().Position.y;

    // 屏幕中心 = 相机位置
    // 屏幕偏移 / zoom = 世界偏移
    float ndcX = (localScreenPos.x / fbW - 0.5f) * 2.0f;
    float ndcY = (localScreenPos.y / fbH - 0.5f) * 2.0f;

    return glm::vec2(
        camX + ndcX * fbW / (2.0f * zoom),
        camY + ndcY * fbH / (2.0f * zoom)
    );
}

void ScenePanel::DrawGrid()
{
    uint32_t fbW = m_Framebuffer->GetWidth();
    uint32_t fbH = m_Framebuffer->GetHeight();
    float zoom = m_Camera.GetZoom();
    float camX = m_Camera.GetTransform().Position.x;
    float camY = m_Camera.GetTransform().Position.y;

    // 居中视口的世界范围
    float halfW = fbW / (2.0f * zoom);
    float halfH = fbH / (2.0f * zoom);
    float viewLeft   = camX - halfW;
    float viewRight  = camX + halfW;
    float viewTop    = camY - halfH;
    float viewBottom = camY + halfH;

    // 自适应网格间距
    float spacing = m_GridSpacing;
    while (spacing * zoom < 8.0f)
        spacing *= 2.0f;

    float startX = floorf(viewLeft / spacing) * spacing;
    float startY = floorf(viewTop / spacing) * spacing;

    float lineWidth = 1.0f / zoom;

    for (float x = startX; x <= viewRight; x += spacing)
    {
        bool isAxis = (fabsf(x) < 0.001f);
        const auto& color = isAxis ? m_GridAxisColor : m_GridColor;
        m_Renderer->DrawColorQuad(x, viewTop, lineWidth, viewBottom - viewTop, color);
    }

    for (float y = startY; y <= viewBottom; y += spacing)
    {
        bool isAxis = (fabsf(y) < 0.001f);
        const auto& color = isAxis ? m_GridAxisColor : m_GridColor;
        m_Renderer->DrawColorQuad(viewLeft, y, viewRight - viewLeft, lineWidth, color);
    }
}
