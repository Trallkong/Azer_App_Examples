//
// Created by opencode on 2026/6/4.
//

#include "azpch.h"
#include "ecs_scene_hierarchy_panel.h"
#include "imgui.h"

namespace azer
{
    void ECSSceneHierarchyPanel::OnImGuiRender()
    {
        ImGui::Begin("ECS Scene Hierarchy");

        if (!m_Scene)
        {
            ImGui::Text("No scene loaded");
            ImGui::End();
            return;
        }

        // 添加实体按钮
        if (ImGui::Button("Add Entity"))
        {
            m_Scene->CreateEntity("New Entity");
        }

        ImGui::Separator();

        // 显示所有实体
        const auto& entities = m_Scene->GetEntities();
        for (size_t i = 0; i < entities.size(); ++i)
        {
            entt::entity entity = entities[i];
            
            // 获取实体名称
            std::string name = "Entity";
            if (m_Scene->GetWorld().HasComponent<NameComponent>(entity))
            {
                auto& nameComponent = m_Scene->GetWorld().GetComponent<NameComponent>(entity);
                name = nameComponent.Name;
            }

            // 重命名模式
            if (m_RenameEntity == entity)
            {
                ImGui::PushID(static_cast<int>(entity));
                
                if (ImGui::InputText("##Rename", m_RenameBuffer, sizeof(m_RenameBuffer), 
                    ImGuiInputTextFlags_EnterReturnsTrue))
                {
                    // 应用重命名
                    if (m_Scene->GetWorld().HasComponent<NameComponent>(entity))
                    {
                        auto& nameComponent = m_Scene->GetWorld().GetComponent<NameComponent>(entity);
                        nameComponent.Name = m_RenameBuffer;
                    }
                    m_RenameEntity = entt::null;
                }
                
                if (!ImGui::IsItemActive() && ImGui::IsMouseClicked(0))
                {
                    m_RenameEntity = entt::null;
                }
                
                ImGui::PopID();
            }
            else
            {
                // 普通显示模式
                ImGui::PushID(static_cast<int>(entity));
                
                bool isSelected = (m_SelectedEntity == entity);
                if (ImGui::Selectable(name.c_str(), isSelected))
                {
                    m_SelectedEntity = entity;
                }

                // 右键菜单
                if (ImGui::BeginPopupContextItem())
                {
                    if (ImGui::MenuItem("Rename"))
                    {
                        m_RenameEntity = entity;
                        strncpy_s(m_RenameBuffer, sizeof(m_RenameBuffer), name.c_str(), sizeof(m_RenameBuffer) - 1);
                        m_RenameBuffer[sizeof(m_RenameBuffer) - 1] = '\0';
                    }
                    
                    if (ImGui::MenuItem("Delete"))
                    {
                        // 如果删除的是选中的实体，清除选择
                        if (m_SelectedEntity == entity)
                        {
                            m_SelectedEntity = entt::null;
                        }
                        
                        m_Scene->RemoveEntity(entity);
                        ImGui::EndPopup();
                        ImGui::PopID();
                        continue;
                    }
                    
                    ImGui::EndPopup();
                }
                
                ImGui::PopID();
            }
        }

        ImGui::End();
    }
}