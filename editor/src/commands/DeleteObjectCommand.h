//
// Created by Aier on 2026/6/1.
//

#pragma once
#include "Command.h"
#include "base/Scene.h"
#include "base/GameObject.h"

namespace azer
{
    class DeleteObjectCommand : public Command
    {
    public:
        DeleteObjectCommand(Scene* scene, GameObjectID targetID)
            : m_Scene(scene), m_TargetID(targetID)
        {
        }

        void Execute() override
        {
            // 取出对象（暂存，不销毁）
            m_Object = m_Scene->TakeObject(m_TargetID);
        }

        void Undo() override
        {
            if (m_Object)
                m_Scene->AddObject(std::move(m_Object));
        }

        std::string GetDescription() const override
        {
            return "Delete Object (ID: " + std::to_string(m_TargetID) + ")";
        }

    private:
        Scene* m_Scene;
        GameObjectID m_TargetID;
        Scope<GameObject> m_Object;  // Execute 时暂存
    };
}
