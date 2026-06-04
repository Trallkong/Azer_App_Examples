//
// Created by Aier on 2026/6/1.
//

#pragma once
#include <Azer.h>
#include "commands/CommandHistory.h"

using namespace azer;

class MoveGizmo
{
public:
    MoveGizmo() = default;

    // 更新逻辑，返回 true 表示消费了鼠标输入
    // worldMouse: 鼠标在世界坐标中的位置
    bool Update(const Camera2D& camera, const glm::vec2& worldMouse,
                GameObject* target, CommandHistory* history);

    // 绘制 gizmo
    void Draw(Renderer& renderer, const Camera2D& camera, GameObject* target);

    // 是否正在拖拽
    bool IsDragging() const { return m_Dragging; }

    // 是否悬停在 gizmo 上
    bool IsHovered() const { return m_HoveredAxis != Axis::None; }

    // 是否激活（悬停或拖拽中）
    bool IsActive() const { return IsHovered() || IsDragging(); }

private:
    enum class Axis { None, X, Y, Both };

    Axis HitTest(const glm::vec2& worldMouse, const glm::vec2& gizmoPos, float zoom);

    Axis m_HoveredAxis = Axis::None;
    Axis m_DragAxis = Axis::None;
    bool m_Dragging = false;

    glm::vec2 m_DragStartWorld{0.0f};
    glm::vec3 m_DragStartPos{0.0f};

    // Gizmo 尺寸常量（屏幕像素）
    static constexpr float AXIS_LENGTH = 80.0f;
    static constexpr float AXIS_THICKNESS = 3.0f;
    static constexpr float ARROW_SIZE = 12.0f;
    static constexpr float CENTER_SIZE = 10.0f;
    static constexpr float HIT_RADIUS = 10.0f;
};
