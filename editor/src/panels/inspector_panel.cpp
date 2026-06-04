//
// Created by Aier on 2026/5/31.
//

#include "inspector_panel.h"
#include "commands/PropertyCommand.h"
#include "imgui.h"

namespace azer
{
    void InspectorPanel::OnImGuiRender()
    {
        ImGui::Begin("Inspector");

        if (!m_Target)
        {
            ImGui::TextUnformatted("No object selected");
            ImGui::End();
            return;
        }

        // ========== Name ==========
        char nameBuf[256];
        strncpy_s(nameBuf, m_Target->GetName().c_str(), sizeof(nameBuf) - 1);

        if (ImGui::IsItemActivated())
            m_DragOldName = m_Target->GetName();

        if (ImGui::InputText("Name", nameBuf, sizeof(nameBuf)))
            m_Target->SetName(nameBuf);

        if (ImGui::IsItemDeactivatedAfterEdit() && m_DragOldName != m_Target->GetName())
        {
            if (m_History)
            {
                m_History->Execute(CreateScope<PropertyCommand<std::string>>(
                    &m_Target->GetNameRef(), m_DragOldName, m_Target->GetName(), "Rename"));
            }
        }

        ImGui::Separator();

        // ========== Transform ==========
        if (ImGui::CollapsingHeader("Transform", ImGuiTreeNodeFlags_DefaultOpen))
        {
            auto& t = m_Target->GetTransform();

            // Position
            float pos[3] = {t.Position.x, t.Position.y, t.Position.z};
            if (ImGui::DragFloat3("Position", pos, 0.5f))
                t.Position = glm::vec3(pos[0], pos[1], pos[2]);
            if (ImGui::IsItemActivated())
                m_DragOldPosition = t.Position;
            if (ImGui::IsItemDeactivatedAfterEdit() && m_DragOldPosition != t.Position)
            {
                if (m_History)
                    m_History->Execute(CreateScope<PropertyCommand<glm::vec3>>(
                        &t.Position, m_DragOldPosition, t.Position, "Move"));
            }

            // Rotation
            float rot[3] = {t.Rotation.x, t.Rotation.y, t.Rotation.z};
            if (ImGui::DragFloat3("Rotation", rot, 0.5f, -360.0f, 360.0f, "%.1f°"))
                t.Rotation = glm::vec3(rot[0], rot[1], rot[2]);
            if (ImGui::IsItemActivated())
                m_DragOldRotation = t.Rotation;
            if (ImGui::IsItemDeactivatedAfterEdit() && m_DragOldRotation != t.Rotation)
            {
                if (m_History)
                    m_History->Execute(CreateScope<PropertyCommand<glm::vec3>>(
                        &t.Rotation, m_DragOldRotation, t.Rotation, "Rotate"));
            }

            // Scale
            float scl[3] = {t.Scale.x, t.Scale.y, t.Scale.z};
            if (ImGui::DragFloat3("Scale", scl, 0.01f, 0.01f, 100.0f, "%.2f"))
                t.Scale = glm::vec3(scl[0], scl[1], scl[2]);
            if (ImGui::IsItemActivated())
                m_DragOldScale = t.Scale;
            if (ImGui::IsItemDeactivatedAfterEdit() && m_DragOldScale != t.Scale)
            {
                if (m_History)
                    m_History->Execute(CreateScope<PropertyCommand<glm::vec3>>(
                        &t.Scale, m_DragOldScale, t.Scale, "Rescale"));
            }
        }

        // ========== Size ==========
        if (ImGui::CollapsingHeader("Size", ImGuiTreeNodeFlags_DefaultOpen))
        {
            auto size = m_Target->GetSize();
            float sizeArr[3] = {size.x, size.y, size.z};

            if (ImGui::DragFloat3("Size", sizeArr, 1.0f, 0.0f, 10000.0f, "%.0f"))
                m_Target->SetSize(glm::vec3(sizeArr[0], sizeArr[1], sizeArr[2]));

            if (ImGui::IsItemActivated())
                m_DragOldSize = size;
            if (ImGui::IsItemDeactivatedAfterEdit())
            {
                auto newSize = m_Target->GetSize();
                if (m_DragOldSize != newSize && m_History)
                {
                    m_History->Execute(CreateScope<PropertyCommand<glm::vec3>>(
                        &m_Target->GetSizeRef(), m_DragOldSize, newSize, "Resize"));
                }
            }
        }

        // ========== Appearance ==========
        if (ImGui::CollapsingHeader("Appearance", ImGuiTreeNodeFlags_DefaultOpen))
        {
            // Color
            glm::vec4 color = m_Target->GetColor();
            if (ImGui::ColorEdit4("Color", &color.x))
                m_Target->SetColor(color);
            if (ImGui::IsItemActivated())
                m_DragOldColor = color;
            if (ImGui::IsItemDeactivatedAfterEdit() && m_DragOldColor != m_Target->GetColor())
            {
                if (m_History)
                    m_History->Execute(CreateScope<PropertyCommand<glm::vec4>>(
                        &m_Target->GetColorRef(), m_DragOldColor, m_Target->GetColor(), "Change Color"));
            }

            // Visibility
            bool visible = m_Target->IsVisible();
            if (ImGui::Checkbox("Visible", &visible))
            {
                if (m_History)
                    m_History->Execute(CreateScope<PropertyCommand<bool>>(
                        &m_Target->GetVisibleRef(), m_Target->IsVisible(), visible, "Toggle Visibility"));
                else
                    m_Target->SetVisible(visible);
            }

            // Texture info (read-only, texture changes go through AssetBrowser)
            auto tex = m_Target->GetTexture();
            ImGui::Text("Texture: %s", tex ? "loaded" : "none");
        }

        ImGui::End();
    }
}
