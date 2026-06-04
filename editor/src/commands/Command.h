//
// Created by Aier on 2026/6/1.
//

#pragma once
#include <string>
#include "base/Base.h"

namespace azer
{
    class Command
    {
    public:
        virtual ~Command() = default;

        // 执行命令（首次调用 + redo）
        virtual void Execute() = 0;

        // 撤销命令
        virtual void Undo() = 0;

        // 描述（用于调试/UI 显示）
        virtual std::string GetDescription() const = 0;
    };
}
