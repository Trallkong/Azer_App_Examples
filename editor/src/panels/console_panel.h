//
// Created by Aier on 2026/5/31.
//

#pragma once
#include <Azer.h>
#include <imgui.h>

class ConsolePanel
{
public:
    ConsolePanel();

    void OnImGuiRender();

    void SetOpen(bool open) { m_Open = open; }
    bool IsOpen() const { return m_Open; }

private:
    void DrawToolbar();
    void DrawLogEntries();
    void CopyToClipboard();

    bool m_Open = true;

    // Level filters
    bool m_ShowTrace = true;
    bool m_ShowDebug = true;
    bool m_ShowInfo = true;
    bool m_ShowWarn = true;
    bool m_ShowError = true;
    bool m_ShowCritical = true;

    // Text search
    char m_FilterBuffer[256] = "";

    // Auto-scroll
    bool m_AutoScroll = true;
    bool m_ScrollToBottom = false;

    // Track last seen entry count for new-entry highlighting
    size_t m_LastEntryCount = 0;
};

