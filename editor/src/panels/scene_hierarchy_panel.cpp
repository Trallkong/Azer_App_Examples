//
// Created by Aier on 2026/5/31.
//

#include "scene_hierarchy_panel.h"
#include "commands/CreateObjectCommand.h"
#include "commands/DeleteObjectCommand.h"
#include "commands/PropertyCommand.h"
#include "imgui.h"

namespace azer
{
    GameObject* SceneHierarchyPanel::GetSelectedObject() const
    {
        if (!m_Scene || m_SelectedID == 0)
            return nullptr;
        return m_Scene->FindObject(m_SelectedID);
    }

    void SceneHierarchyPanel::OnImGuiRender()
    {
        ImGui::Begin("Scene Hierarchy");

        if (!m_Scene)
        {
            ImGui::TextUnformatted("No scene loaded");
            ImGui::End();
            return;
        }

        // ========== 工具栏 ==========
        if (ImGui::Button("+ Add"))
        {
            if (m_History)
            {
                m_History->Execute(CreateScope<CreateObjectCommand>(m_Scene, "GameObject"));
            }
            else
            {
                m_Scene->CreateObject();
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Clear"))
        {
            // Clear 不走 undo（太复杂，直接清空历史）
            m_Scene->Clear();
            m_SelectedID = 0;
            if (m_History) m_History->Clear();
        }

        ImGui::Separator();

        // ========== 对象列表 ==========
        const auto& objects = m_Scene->GetObjects();
        for (const auto& obj : objects)
        {
            ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_OpenOnDoubleClick
                | ImGuiTreeNodeFlags_SpanAvailWidth
                | ImGuiTreeNodeFlags_Leaf
                | ImGuiTreeNodeFlags_NoTreePushOnOpen;

            if (m_SelectedID == obj->GetID())
                flags |= ImGuiTreeNodeFlags_Selected;

            ImGui::PushID(static_cast<int>(obj->GetID()));
            bool opened = ImGui::TreeNodeEx(
                reinterpret_cast<void*>(static_cast<uintptr_t>(obj->GetID())),
                flags,
                "%s", obj->GetName().c_str()
            );

            if (ImGui::IsItemClicked())
                m_SelectedID = obj->GetID();

            // 右键菜单
            if (ImGui::BeginPopupContextItem())
            {
                if (ImGui::MenuItem("Delete"))
                {
                    GameObjectID idToDelete = obj->GetID();
                    if (m_History)
                    {
                        // 先取消选中（如果删的是选中对象）
                        if (m_SelectedID == idToDelete)
                            m_SelectedID = 0;
                        m_History->Execute(CreateScope<DeleteObjectCommand>(m_Scene, idToDelete));
                    }
                    else
                    {
                        if (m_SelectedID == idToDelete)
                            m_SelectedID = 0;
                        m_Scene->RemoveObject(idToDelete);
                    }
                }
                if (ImGui::MenuItem("Rename"))
                {
                    m_RenameID = obj->GetID();
                    m_RenameOldName = obj->GetName();
                    strncpy_s(m_RenameBuffer, obj->GetName().c_str(), sizeof(m_RenameBuffer) - 1);
                }
                ImGui::EndPopup();
            }

            // 重命名输入框
            if (m_RenameID == obj->GetID())
            {
                ImGui::SetKeyboardFocusHere();
                if (ImGui::InputText("##rename", m_RenameBuffer, sizeof(m_RenameBuffer),
                    ImGuiInputTextFlags_EnterReturnsTrue))
                {
                    std::string newName(m_RenameBuffer);
                    if (newName != m_RenameOldName)
                    {
                        if (m_History)
                        {
                            m_History->Execute(CreateScope<PropertyCommand<std::string>>(
                                &obj->GetNameRef(), m_RenameOldName, newName, "Rename"));
                        }
                        else
                        {
                            obj->SetName(newName);
                        }
                    }
                    m_RenameID = 0;
                }
                if (!ImGui::IsItemFocused())
                    m_RenameID = 0;
            }

            ImGui::PopID();
        }

        ImGui::End();
    }
}
