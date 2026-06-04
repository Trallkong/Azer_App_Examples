//
// Created by Aier on 2026/6/1.
//

#pragma once
#include "Command.h"
#include <vector>

namespace azer
{
    class CommandHistory
    {
    public:
        explicit CommandHistory(size_t maxHistory = 100);

        // 执行一个命令并压入 undo 栈，清空 redo 栈
        void Execute(Scope<Command> cmd);

        // 撤销
        void Undo();

        // 重做
        void Redo();

        bool CanUndo() const { return !m_UndoStack.empty(); }
        bool CanRedo() const { return !m_RedoStack.empty(); }

        // 获取栈顶描述（用于调试）
        std::string GetUndoDescription() const;
        std::string GetRedoDescription() const;

        // 清空所有历史
        void Clear();

        size_t GetUndoCount() const { return m_UndoStack.size(); }
        size_t GetRedoCount() const { return m_RedoStack.size(); }

    private:
        std::vector<Scope<Command>> m_UndoStack;
        std::vector<Scope<Command>> m_RedoStack;
        size_t m_MaxHistory;
    };
}
