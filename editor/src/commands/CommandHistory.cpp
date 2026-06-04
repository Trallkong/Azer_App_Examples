//
// Created by Aier on 2026/6/1.
//

#include "CommandHistory.h"
#include "base/Logger.h"

namespace azer
{
    CommandHistory::CommandHistory(size_t maxHistory)
        : m_MaxHistory(maxHistory)
    {
    }

    void CommandHistory::Execute(Scope<Command> cmd)
    {
        if (!cmd) return;

        cmd->Execute();
        m_UndoStack.push_back(std::move(cmd));

        // 超出历史上限，丢弃最旧的
        if (m_UndoStack.size() > m_MaxHistory)
            m_UndoStack.erase(m_UndoStack.begin());

        // 新操作清空 redo 栈
        m_RedoStack.clear();
    }

    void CommandHistory::Undo()
    {
        if (m_UndoStack.empty()) return;

        auto cmd = std::move(m_UndoStack.back());
        m_UndoStack.pop_back();

        cmd->Undo();
        m_RedoStack.push_back(std::move(cmd));

        AZ_CORE_INFO("Undo: {}", m_RedoStack.back()->GetDescription());
    }

    void CommandHistory::Redo()
    {
        if (m_RedoStack.empty()) return;

        auto cmd = std::move(m_RedoStack.back());
        m_RedoStack.pop_back();

        cmd->Execute();
        m_UndoStack.push_back(std::move(cmd));

        AZ_CORE_INFO("Redo: {}", m_UndoStack.back()->GetDescription());
    }

    std::string CommandHistory::GetUndoDescription() const
    {
        return m_UndoStack.empty() ? "(empty)" : m_UndoStack.back()->GetDescription();
    }

    std::string CommandHistory::GetRedoDescription() const
    {
        return m_RedoStack.empty() ? "(empty)" : m_RedoStack.back()->GetDescription();
    }

    void CommandHistory::Clear()
    {
        m_UndoStack.clear();
        m_RedoStack.clear();
    }
}
