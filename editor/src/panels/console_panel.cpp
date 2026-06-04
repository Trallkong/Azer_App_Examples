//
// Created by Aier on 2026/5/31.
//

#include "console_panel.h"

#include <base/ConsoleSink.h>
#include <base/Logger.h>
#include <imgui.h>

ConsolePanel::ConsolePanel()
{
}

void ConsolePanel::OnImGuiRender()
{
    if (!m_Open) return;

    ImGui::SetNextWindowSize(ImVec2(600, 400), ImGuiCond_FirstUseEver);
    if (!ImGui::Begin("Console", &m_Open))
    {
        ImGui::End();
        return;
    }

    DrawToolbar();
    ImGui::Separator();
    DrawLogEntries();

    ImGui::End();
}

void ConsolePanel::DrawToolbar()
{
    // Level filter toggles
    ImGui::PushStyleColor(ImGuiCol_Button, m_ShowTrace ? ImVec4(0.5f, 0.5f, 0.5f, 1.0f) : ImVec4(0.2f, 0.2f, 0.2f, 0.5f));
    if (ImGui::SmallButton("Trace")) m_ShowTrace = !m_ShowTrace;
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, m_ShowDebug ? ImVec4(0.5f, 0.5f, 0.5f, 1.0f) : ImVec4(0.2f, 0.2f, 0.2f, 0.5f));
    if (ImGui::SmallButton("Debug")) m_ShowDebug = !m_ShowDebug;
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, m_ShowInfo ? ImVec4(0.2f, 0.5f, 0.8f, 1.0f) : ImVec4(0.2f, 0.2f, 0.2f, 0.5f));
    if (ImGui::SmallButton("Info")) m_ShowInfo = !m_ShowInfo;
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, m_ShowWarn ? ImVec4(0.8f, 0.7f, 0.2f, 1.0f) : ImVec4(0.2f, 0.2f, 0.2f, 0.5f));
    if (ImGui::SmallButton("Warn")) m_ShowWarn = !m_ShowWarn;
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, m_ShowError ? ImVec4(0.8f, 0.2f, 0.2f, 1.0f) : ImVec4(0.2f, 0.2f, 0.2f, 0.5f));
    if (ImGui::SmallButton("Error")) m_ShowError = !m_ShowError;
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, m_ShowCritical ? ImVec4(0.6f, 0.0f, 0.0f, 1.0f) : ImVec4(0.2f, 0.2f, 0.2f, 0.5f));
    if (ImGui::SmallButton("Critical")) m_ShowCritical = !m_ShowCritical;
    ImGui::PopStyleColor();

    // Clear button
    ImGui::SameLine(ImGui::GetWindowWidth() - 160);
    if (ImGui::SmallButton("Clear"))
    {
        auto sink = azer::GetConsoleSink();
        if (sink) sink->Clear();
    }

    // Copy button
    ImGui::SameLine();
    if (ImGui::SmallButton("Copy"))
        CopyToClipboard();

    // Auto-scroll toggle
    ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &m_AutoScroll);

    // Text filter
    ImGui::SetNextItemWidth(-1);
    ImGui::InputTextWithHint("##Filter", "Filter logs...", m_FilterBuffer, sizeof(m_FilterBuffer));
}

void ConsolePanel::DrawLogEntries()
{
    auto sink = azer::GetConsoleSink();
    if (!sink) return;

    const auto& entries = sink->GetEntries();

    // Child window for scrolling
    ImGui::BeginChild("LogScrollRegion", ImVec2(0, 0), ImGuiChildFlags_None, ImGuiWindowFlags_HorizontalScrollbar);

    for (size_t i = 0; i < entries.size(); ++i)
    {
        const auto& entry = entries[i];

        // Level filter
        if (!m_ShowTrace && entry.level == spdlog::level::trace) continue;
        if (!m_ShowDebug && entry.level == spdlog::level::debug) continue;
        if (!m_ShowInfo && entry.level == spdlog::level::info) continue;
        if (!m_ShowWarn && entry.level == spdlog::level::warn) continue;
        if (!m_ShowError && entry.level == spdlog::level::err) continue;
        if (!m_ShowCritical && entry.level == spdlog::level::critical) continue;

        // Text filter
        if (m_FilterBuffer[0] != '\0')
        {
            if (entry.message.find(m_FilterBuffer) == std::string::npos)
                continue;
        }

        // Color by level
        ImVec4 color;
        switch (entry.level)
        {
        case spdlog::level::trace:    color = ImVec4(0.6f, 0.6f, 0.6f, 1.0f); break;
        case spdlog::level::debug:    color = ImVec4(0.7f, 0.7f, 0.7f, 1.0f); break;
        case spdlog::level::info:     color = ImVec4(0.8f, 0.8f, 0.8f, 1.0f); break;
        case spdlog::level::warn:     color = ImVec4(1.0f, 0.85f, 0.3f, 1.0f); break;
        case spdlog::level::err:      color = ImVec4(1.0f, 0.3f, 0.3f, 1.0f); break;
        case spdlog::level::critical: color = ImVec4(1.0f, 0.0f, 0.0f, 1.0f); break;
        default:                      color = ImVec4(0.8f, 0.8f, 0.8f, 1.0f); break;
        }

        // New entry highlight
        bool isNew = (i >= m_LastEntryCount);
        if (isNew)
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(color.x * 1.2f, color.y * 1.2f, color.z * 1.2f, 1.0f));
        else
            ImGui::PushStyleColor(ImGuiCol_Text, color);

        ImGui::TextUnformatted(entry.message.c_str());
        ImGui::PopStyleColor();
    }

    m_LastEntryCount = entries.size();

    // Auto-scroll
    if (m_ScrollToBottom || (m_AutoScroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY()))
        ImGui::SetScrollHereY(1.0f);
    m_ScrollToBottom = false;

    ImGui::EndChild();
}

void ConsolePanel::CopyToClipboard()
{
    auto sink = azer::GetConsoleSink();
    if (!sink) return;

    std::string clipboard;
    for (const auto& entry : sink->GetEntries())
    {
        if (!m_ShowTrace && entry.level == spdlog::level::trace) continue;
        if (!m_ShowDebug && entry.level == spdlog::level::debug) continue;
        if (!m_ShowInfo && entry.level == spdlog::level::info) continue;
        if (!m_ShowWarn && entry.level == spdlog::level::warn) continue;
        if (!m_ShowError && entry.level == spdlog::level::err) continue;
        if (!m_ShowCritical && entry.level == spdlog::level::critical) continue;

        if (m_FilterBuffer[0] != '\0')
        {
            if (entry.message.find(m_FilterBuffer) == std::string::npos)
                continue;
        }

        clipboard += entry.message;
    }

    ImGui::SetClipboardText(clipboard.c_str());
}
