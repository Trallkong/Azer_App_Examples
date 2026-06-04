//
// Created by Aier on 2026/5/31.
//

#pragma once
#include "base/Scene.h"
#include "base/GameObject.h"
#include "commands/CommandHistory.h"
#include <functional>

namespace azer
{
    class SceneHierarchyPanel
    {
    public:
        SceneHierarchyPanel() = default;
        ~SceneHierarchyPanel() = default;

        void SetScene(Scene* scene) { m_Scene = scene; }
        Scene* GetScene() const { return m_Scene; }

        void SetHistory(CommandHistory* history) { m_History = history; }

        // 选中的对象
        GameObjectID GetSelectedID() const { return m_SelectedID; }
        GameObject* GetSelectedObject() const;
        bool HasSelection() const { return m_SelectedID != 0; }
        void ClearSelection() { m_SelectedID = 0; }
        void SetSelectedID(GameObjectID id) { m_SelectedID = id; }

        void OnImGuiRender();

    private:
        Scene* m_Scene = nullptr;
        CommandHistory* m_History = nullptr;
        GameObjectID m_SelectedID = 0;
        GameObjectID m_RenameID = 0;
        char m_RenameBuffer[256] = {};
        std::string m_RenameOldName;  // 重命名前的旧名称
    };
}
