//
// Created by Aier on 2026/6/1.
//

#include "MoveGizmo.h"
#include "commands/PropertyCommand.h"
#include "imgui.h"

bool MoveGizmo::Update(const Camera2D& camera, const glm::vec2& worldMouse,
                       GameObject* target, CommandHistory* history)
{
    if (!target) return false;

    float zoom = camera.GetZoom();
    glm::vec2 gizmoPos(target->GetTransform().Position);

    // ===== Hit Test（不拖拽时才检测）=====
    if (!m_Dragging)
        m_HoveredAxis = HitTest(worldMouse, gizmoPos, zoom);

    // ===== 拖拽开始 =====
    if (m_HoveredAxis != Axis::None && !m_Dragging &&
        ImGui::IsMouseClicked(ImGuiMouseButton_Left))
    {
        m_Dragging = true;
        m_DragAxis = m_HoveredAxis;
        m_DragStartWorld = worldMouse;
        m_DragStartPos = target->GetTransform().Position;
    }

    // ===== 拖拽中 =====
    if (m_Dragging)
    {
        glm::vec2 delta = worldMouse - m_DragStartWorld;
        glm::vec3 newPos = m_DragStartPos;

        if (m_DragAxis == Axis::X)
            newPos.x += delta.x;
        else if (m_DragAxis == Axis::Y)
            newPos.y += delta.y;
        else  // Both
        {
            newPos.x += delta.x;
            newPos.y += delta.y;
        }

        target->GetTransform().Position = newPos;

        // 松开鼠标 → 结束拖拽，推命令
        if (!ImGui::IsMouseDown(ImGuiMouseButton_Left))
        {
            m_Dragging = false;
            if (history && m_DragStartPos != newPos)
            {
                history->Execute(CreateScope<PropertyCommand<glm::vec3>>(
                    &target->GetTransform().Position,
                    m_DragStartPos, newPos, "Move Gizmo"));
            }
        }

        return true;  // 拖拽中，消费输入
    }

    // 悬停时也消费输入（阻止点击穿透）
    return m_HoveredAxis != Axis::None;
}

MoveGizmo::Axis MoveGizmo::HitTest(const glm::vec2& worldMouse,
                                    const glm::vec2& gizmoPos, float zoom)
{
    float axisLen = AXIS_LENGTH / zoom;
    float hitR = HIT_RADIUS / zoom;

    // X 轴：从 gizmoPos 向右延伸
    if (worldMouse.x >= gizmoPos.x - hitR &&
        worldMouse.x <= gizmoPos.x + axisLen + hitR &&
        std::abs(worldMouse.y - gizmoPos.y) < hitR)
    {
        return Axis::X;
    }

    // Y 轴：从 gizmoPos 向下延伸（2D Y 轴向下为正）
    if (worldMouse.y >= gizmoPos.y - hitR &&
        worldMouse.y <= gizmoPos.y + axisLen + hitR &&
        std::abs(worldMouse.x - gizmoPos.x) < hitR)
    {
        return Axis::Y;
    }

    // 中心区域
    if (glm::length(worldMouse - gizmoPos) < hitR * 1.5f)
        return Axis::Both;

    return Axis::None;
}

void MoveGizmo::Draw(Renderer& renderer, const Camera2D& camera, GameObject* target)
{
    if (!target) return;

    float zoom = camera.GetZoom();
    float axisLen = AXIS_LENGTH / zoom;
    float thickness = AXIS_THICKNESS / zoom;
    float arrowSz = ARROW_SIZE / zoom;
    float centerSz = CENTER_SIZE / zoom;

    glm::vec2 pos(target->GetTransform().Position);

    // 颜色
    bool xHot = (m_HoveredAxis == Axis::X || m_DragAxis == Axis::X);
    bool yHot = (m_HoveredAxis == Axis::Y || m_DragAxis == Axis::Y);

    glm::vec4 xColor = xHot
        ? glm::vec4(1.0f, 0.5f, 0.5f, 1.0f)
        : glm::vec4(0.9f, 0.15f, 0.15f, 1.0f);
    glm::vec4 yColor = yHot
        ? glm::vec4(0.5f, 1.0f, 0.5f, 1.0f)
        : glm::vec4(0.15f, 0.9f, 0.15f, 1.0f);
    glm::vec4 centerColor = glm::vec4(0.85f, 0.85f, 0.85f, 1.0f);

    // ===== X 轴 =====
    // 轴身
    renderer.DrawColorQuad(pos.x, pos.y - thickness * 0.5f,
                           axisLen, thickness, xColor);
    // 箭头
    renderer.DrawColorQuad(pos.x + axisLen - arrowSz,
                           pos.y - arrowSz * 0.5f,
                           arrowSz, arrowSz, xColor);

    // ===== Y 轴 =====
    // 轴身
    renderer.DrawColorQuad(pos.x - thickness * 0.5f, pos.y,
                           thickness, axisLen, yColor);
    // 箭头
    renderer.DrawColorQuad(pos.x - arrowSz * 0.5f,
                           pos.y + axisLen - arrowSz,
                           arrowSz, arrowSz, yColor);

    // ===== 中心 =====
    renderer.DrawColorQuad(pos.x - centerSz * 0.5f,
                           pos.y - centerSz * 0.5f,
                           centerSz, centerSz, centerColor);
}
