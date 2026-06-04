//
// Created by Aier on 2026/6/1.
//

#pragma once
#include "Command.h"
#include <string>

namespace azer
{
    // 通用属性变更命令
    // T 必须支持 operator!= 和拷贝
    template<typename T>
    class PropertyCommand : public Command
    {
    public:
        PropertyCommand(T* target, const T& oldValue, const T& newValue, const std::string& desc)
            : m_Target(target), m_OldValue(oldValue), m_NewValue(newValue), m_Description(desc)
        {
        }

        void Execute() override { *m_Target = m_NewValue; }
        void Undo() override { *m_Target = m_OldValue; }
        std::string GetDescription() const override { return m_Description; }

    private:
        T* m_Target;
        T m_OldValue;
        T m_NewValue;
        std::string m_Description;
    };
}
