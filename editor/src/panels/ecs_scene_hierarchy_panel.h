//
// Created by opencode on 2026/6/4.
//

#pragma once

#include "ecs/ECSScene.h"
#include "ecs/Components.h"
#include "commands/CommandHistory.h"
#include <functional>

namespace azer
{
    class ECSSceneHierarchyPanel
    {
    public:
        ECSSceneHierarchyPanel() = default;
        ~ECSSceneHierarchyPanel() = default;

        void SetScene(ECSScene* scene) { m_Scene = scene; }
        ECSScene* GetScene() const { return m_Scene; }

        void SetHistory(CommandHistory* history) { m_History = history; }

        // 选中的实体
        entt::entity GetSelectedEntity() const { return m_SelectedEntity; }
        bool HasSelection() const { return m_SelectedEntity != entt::null; }
        void ClearSelection() { m_SelectedEntity = entt::null; }
        void SetSelectedEntity(entt::entity entity) { m_SelectedEntity = entity; }

        void OnImGuiRender();

    private:
        ECSScene* m_Scene = nullptr;
        CommandHistory* m_History = nullptr;
        entt::entity m_SelectedEntity = entt::null;
        entt::entity m_RenameEntity = entt::null;
        char m_RenameBuffer[256] = {};
    };
}