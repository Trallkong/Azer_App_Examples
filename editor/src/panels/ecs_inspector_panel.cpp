//
// Created by opencode on 2026/6/4.
//

#include "azpch.h"
#include "ecs_inspector_panel.h"
#include "imgui.h"
#include "glm/gtc/type_ptr.hpp"

namespace azer
{
    void ECSInspectorPanel::OnImGuiRender()
    {
        if (m_Target == entt::null || !m_World)
        {
            ImGui::Text("No entity selected");
            return;
        }

        ImGui::Begin("ECS Inspector");

        // 绘制各个组件
        if (m_World->HasComponent<IDComponent>(m_Target))
        {
            DrawIDComponent();
        }

        if (m_World->HasComponent<NameComponent>(m_Target))
        {
            DrawNameComponent();
        }

        if (m_World->HasComponent<TransformComponent>(m_Target))
        {
            DrawTransformComponent();
        }

        if (m_World->HasComponent<RenderComponent>(m_Target))
        {
            DrawRenderComponent();
        }

        if (m_World->HasComponent<PhysicsComponent>(m_Target))
        {
            DrawPhysicsComponent();
        }

        if (m_World->HasComponent<CollisionComponent>(m_Target))
        {
            DrawCollisionComponent();
        }

        if (m_World->HasComponent<TagComponent>(m_Target))
        {
            DrawTagComponent();
        }

        if (m_World->HasComponent<CameraComponent>(m_Target))
        {
            DrawCameraComponent();
        }

        if (m_World->HasComponent<LightComponent>(m_Target))
        {
            DrawLightComponent();
        }

        // 添加组件按钮
        if (ImGui::Button("Add Component"))
        {
            ImGui::OpenPopup("AddComponentPopup");
        }

        if (ImGui::BeginPopup("AddComponentPopup"))
        {
            if (ImGui::MenuItem("Transform"))
            {
                if (!m_World->HasComponent<TransformComponent>(m_Target))
                {
                    m_World->AddComponent<TransformComponent>(m_Target);
                }
            }
            if (ImGui::MenuItem("Render"))
            {
                if (!m_World->HasComponent<RenderComponent>(m_Target))
                {
                    m_World->AddComponent<RenderComponent>(m_Target);
                }
            }
            if (ImGui::MenuItem("Physics"))
            {
                if (!m_World->HasComponent<PhysicsComponent>(m_Target))
                {
                    m_World->AddComponent<PhysicsComponent>(m_Target);
                }
            }
            if (ImGui::MenuItem("Collision"))
            {
                if (!m_World->HasComponent<CollisionComponent>(m_Target))
                {
                    m_World->AddComponent<CollisionComponent>(m_Target);
                }
            }
            if (ImGui::MenuItem("Tag"))
            {
                if (!m_World->HasComponent<TagComponent>(m_Target))
                {
                    m_World->AddComponent<TagComponent>(m_Target);
                }
            }
            if (ImGui::MenuItem("Camera"))
            {
                if (!m_World->HasComponent<CameraComponent>(m_Target))
                {
                    m_World->AddComponent<CameraComponent>(m_Target);
                }
            }
            if (ImGui::MenuItem("Light"))
            {
                if (!m_World->HasComponent<LightComponent>(m_Target))
                {
                    m_World->AddComponent<LightComponent>(m_Target);
                }
            }
            ImGui::EndPopup();
        }

        ImGui::End();
    }

    void ECSInspectorPanel::DrawIDComponent()
    {
        auto& component = m_World->GetComponent<IDComponent>(m_Target);
        ImGui::Text("ID: %llu", component.ID);
    }

    void ECSInspectorPanel::DrawNameComponent()
    {
        auto& component = m_World->GetComponent<NameComponent>(m_Target);
        
        char buffer[256];
        strncpy_s(buffer, sizeof(buffer), component.Name.c_str(), sizeof(buffer) - 1);
        buffer[sizeof(buffer) - 1] = '\0';
        
        if (ImGui::InputText("Name", buffer, sizeof(buffer)))
        {
            component.Name = buffer;
        }
    }

    void ECSInspectorPanel::DrawTransformComponent()
    {
        auto& component = m_World->GetComponent<TransformComponent>(m_Target);
        
        if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::DragFloat3("Position", glm::value_ptr(component.Transform.Position), 0.1f);
            ImGui::DragFloat3("Rotation", glm::value_ptr(component.Transform.Rotation), 0.1f);
            ImGui::DragFloat3("Scale", glm::value_ptr(component.Transform.Scale), 0.1f, 0.0f, 100.0f);
        }
    }

    void ECSInspectorPanel::DrawRenderComponent()
    {
        auto& component = m_World->GetComponent<RenderComponent>(m_Target);
        
        if (ImGui::CollapsingHeader("Render", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::DragFloat3("Size", glm::value_ptr(component.Size), 0.1f);
            ImGui::ColorEdit4("Color", glm::value_ptr(component.Color));
            ImGui::Checkbox("Visible", &component.Visible);
            
            // 纹理路径显示
            ImGui::Text("Texture: %s", component.TexturePath.c_str());
        }
    }

    void ECSInspectorPanel::DrawPhysicsComponent()
    {
        auto& component = m_World->GetComponent<PhysicsComponent>(m_Target);
        
        if (ImGui::CollapsingHeader("Physics", ImGuiTreeNodeFlags_DefaultOpen))
        {
            ImGui::DragFloat3("Velocity", glm::value_ptr(component.Velocity), 0.1f);
            ImGui::DragFloat3("Acceleration", glm::value_ptr(component.Acceleration), 0.1f);
            ImGui::DragFloat("Mass", &component.Mass, 0.1f, 0.0f, 1000.0f);
            ImGui::Checkbox("Is Static", &component.IsStatic);
        }
    }

    void ECSInspectorPanel::DrawCollisionComponent()
    {
        auto& component = m_World->GetComponent<CollisionComponent>(m_Target);
        
        if (ImGui::CollapsingHeader("Collision", ImGuiTreeNodeFlags_DefaultOpen))
        {
            const char* colliderTypeNames[] = { "AABB", "Sphere" };
            int currentType = static_cast<int>(component.ColliderType);
            if (ImGui::Combo("Collider Type", &currentType, colliderTypeNames, IM_ARRAYSIZE(colliderTypeNames)))
            {
                component.ColliderType = static_cast<CollisionComponent::Type>(currentType);
            }
            
            ImGui::DragFloat3("Size", glm::value_ptr(component.Size), 0.1f);
            ImGui::Checkbox("Is Trigger", &component.IsTrigger);
        }
    }

    void ECSInspectorPanel::DrawTagComponent()
    {
        auto& component = m_World->GetComponent<TagComponent>(m_Target);
        
        char buffer[256];
        strncpy_s(buffer, sizeof(buffer), component.Tag.c_str(), sizeof(buffer) - 1);
        buffer[sizeof(buffer) - 1] = '\0';
        
        if (ImGui::InputText("Tag", buffer, sizeof(buffer)))
        {
            component.Tag = buffer;
        }
    }

    void ECSInspectorPanel::DrawCameraComponent()
    {
        auto& component = m_World->GetComponent<CameraComponent>(m_Target);
        
        if (ImGui::CollapsingHeader("Camera", ImGuiTreeNodeFlags_DefaultOpen))
        {
            const char* cameraTypeNames[] = { "Perspective", "Orthographic" };
            int currentType = static_cast<int>(component.CameraType);
            if (ImGui::Combo("Camera Type", &currentType, cameraTypeNames, IM_ARRAYSIZE(cameraTypeNames)))
            {
                component.CameraType = static_cast<CameraComponent::Type>(currentType);
            }
            
            ImGui::DragFloat("FOV", &component.FOV, 0.1f, 1.0f, 180.0f);
            ImGui::DragFloat("Near Plane", &component.NearPlane, 0.01f, 0.0f, 100.0f);
            ImGui::DragFloat("Far Plane", &component.FarPlane, 0.1f, 0.0f, 10000.0f);
            ImGui::DragFloat("Ortho Size", &component.OrthoSize, 0.1f, 0.0f, 1000.0f);
            ImGui::Checkbox("Is Primary", &component.IsPrimary);
        }
    }

    void ECSInspectorPanel::DrawLightComponent()
    {
        auto& component = m_World->GetComponent<LightComponent>(m_Target);
        
        if (ImGui::CollapsingHeader("Light", ImGuiTreeNodeFlags_DefaultOpen))
        {
            const char* lightTypeNames[] = { "Directional", "Point", "Spot" };
            int currentType = static_cast<int>(component.LightType);
            if (ImGui::Combo("Light Type", &currentType, lightTypeNames, IM_ARRAYSIZE(lightTypeNames)))
            {
                component.LightType = static_cast<LightComponent::Type>(currentType);
            }
            
            ImGui::ColorEdit3("Color", glm::value_ptr(component.Color));
            ImGui::DragFloat("Intensity", &component.Intensity, 0.01f, 0.0f, 100.0f);
            ImGui::DragFloat("Range", &component.Range, 0.1f, 0.0f, 1000.0f);
            ImGui::DragFloat("Spot Angle", &component.SpotAngle, 0.1f, 0.0f, 180.0f);
        }
    }
}