//
// Created by opencode on 2026/6/4.
//

#pragma once

#include "ecs/World.h"
#include "ecs/Components.h"
#include "commands/CommandHistory.h"

namespace azer
{
    class ECSInspectorPanel
    {
    public:
        ECSInspectorPanel() = default;
        ~ECSInspectorPanel() = default;

        void SetTarget(entt::entity entity, World* world) 
        { 
            m_Target = entity; 
            m_World = world;
        }
        
        entt::entity GetTarget() const { return m_Target; }
        World* GetWorld() const { return m_World; }

        void SetHistory(CommandHistory* history) { m_History = history; }

        void OnImGuiRender();

    private:
        void DrawIDComponent();
        void DrawNameComponent();
        void DrawTransformComponent();
        void DrawRenderComponent();
        void DrawPhysicsComponent();
        void DrawCollisionComponent();
        void DrawTagComponent();
        void DrawCameraComponent();
        void DrawLightComponent();

        entt::entity m_Target = entt::null;
        World* m_World = nullptr;
        CommandHistory* m_History = nullptr;
    };
}