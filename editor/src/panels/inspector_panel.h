//
// Created by Aier on 2026/5/31.
//

#pragma once
#include "base/GameObject.h"
#include "commands/CommandHistory.h"

namespace azer
{
    class InspectorPanel
    {
    public:
        InspectorPanel() = default;
        ~InspectorPanel() = default;

        void SetTarget(GameObject* obj) { m_Target = obj; }
        GameObject* GetTarget() const { return m_Target; }

        void SetHistory(CommandHistory* history) { m_History = history; }

        void OnImGuiRender();

    private:
        GameObject* m_Target = nullptr;
        CommandHistory* m_History = nullptr;

        // 拖拽开始时捕获的旧值
        glm::vec3 m_DragOldPosition{0.0f};
        glm::vec3 m_DragOldRotation{0.0f};
        glm::vec3 m_DragOldScale{1.0f};
        glm::vec3 m_DragOldSize{0.0f};
        glm::vec4 m_DragOldColor{1.0f};
        bool m_DragOldVisible = true;
        std::string m_DragOldName;
    };
}
